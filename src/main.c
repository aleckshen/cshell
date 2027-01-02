#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>

#include "execute.h"
#include "input.h"

void cshell_loop(void) {
  char *line;
  char **args;
  int status;

  do {
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
      printf("%s > ", cwd);
    } else {
      perror("getcwd() error");
      printf("> ");
    }

    line = cshell_read_line();
    args = cshell_split_line(line);
    status = cshell_execute(args);

    free(line);
    free(args);
  } while (status);
}

int main(void) {
  // run loop
  cshell_loop();
  return EXIT_SUCCESS;
}
