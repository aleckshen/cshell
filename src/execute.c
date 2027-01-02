#include "execute.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/wait.h>
#include <unistd.h>

#include "builtins.h"

int cshell_launch(char **args) {
  pid_t pid;
  int status;

  pid = fork();
  if (pid == 0) {
    // child process
    if (execvp(args[0], args) == -1) {
      perror("cshell");
    }
    _exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // error with forking
    perror("cshell");
  } else {
    // parent process
    do {
      waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}

int cshell_execute(char **args) {
  int i;

  if (args[0] == NULL) {
    // empty command entered
    return 1;
  }

  for (i = 0; i < cshell_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return cshell_launch(args);
}
