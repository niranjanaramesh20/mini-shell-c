#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h> 
#include <errno.h>

int main (int argc, char *argv[]) {
const char *builtins[] = {"echo", "exit", "type", "pwd", NULL};

  while(1){
  //Flush after every printf
  setbuf(stdout, NULL);

  printf("$ ");

  //wait for user input
  char command[1024];
  fgets(command, sizeof(command), stdin);

  //Remove the trailing newline
  command[strlen(command) - 1] = '\0';

  if (strcmp(command, "exit") == 0)
    return 0;
    
  else if (strncmp (command, "echo ", 5) == 0) {
    printf("%s\n", command + 5);

  } else if (strncmp (command, "pwd", 3) == 0) {
    char* cwd = getcwd(NULL, 0);
    printf("%s\n", cwd);
    free(cwd);
    
  } else if (strncmp (command, "cd ", 3) == 0) {
    if (chdir (command + 3) != 0) {
      if (strcmp (command + 3, "~") == 0 ) {
        char * home = getenv("HOME");
        chdir(home);

      } else 
        fprintf(stderr, "cd: %s: %s\n", command + 3, strerror(errno));
    }

  }else if (strncmp (command, "type ", 5) == 0) {
    bool found = false;

    for (int i = 0; i < 4; i++) {
      if (strcmp(builtins[i], command + 5) == 0) {
        printf("%s is a shell builtin\n", command + 5);
        found = true ;
        break;
      }
    }

    if (!found) {
      char* path_env = getenv("PATH");
      char* path_copy = strdup(path_env);
      char* dir = strtok(path_copy, ":");
      char full_path[1024];

      while (dir != NULL){
        snprintf( full_path, sizeof(full_path), "%s/%s", dir, command + 5);  

        if(access(full_path, X_OK) == 0) {
          printf("%s is %s\n", command + 5, full_path);
          found = true;
          break;
        } 
        dir = strtok(NULL, ":");
        }
      }

      if (!found)
        printf("%s: not found\n", command + 5);

    } else {
      char *args[100];
      int i = 0;

      char *token = strtok(command, " ");

      while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " ");
      }

      args[i] = NULL;

      pid_t pid = fork();

      if (pid == 0) {
        execvp(args[0], args);
        printf("%s: command not found\n", args[0]);
        exit(1);
      } else {
        waitpid(pid, NULL, 0);
      }
    }
  }
  return 0;
}