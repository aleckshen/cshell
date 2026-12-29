#include <stdio.h>
#include <stdlib.h>

void cshell_loop(void) {
  // char *line;
  // char **args;
  // int status;

  do {
    printf("> ");
    // line = cshell_read_line();
    // args = chsell_split_line(line);
    // status = cshell_execute(args);

    // free(line);
    // free(args);
  } while (1);
}

int main(void) {
  // run loop
  cshell_loop();
  return EXIT_SUCCESS;
}
