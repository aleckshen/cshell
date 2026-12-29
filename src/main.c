#include <stdio.h>
#include <stdlib.h>

#define CSHELL_RL_BUFSIZE 1024

char *cshell_read_line() {
  int bufsize = CSHELL_RL_BUFSIZE;
  int position = 0;
  char *buffer = malloc(sizeof(char) * bufsize);
  int ch;

  if (!buffer) {
    fprintf(stderr, "cshell: allocation error\n");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // read character
    ch = getchar();

    // stops infinite loop on ctrl-d
    if (ch == EOF && position == 0) {
      free(buffer);
      exit(EXIT_SUCCESS);
    }

    // if we hit eof or new line we replace it with a null
    // terminator and return
    if (ch == EOF || ch == '\n') {
      buffer[position] = '\0';
      return buffer;
    } else {
      buffer[position] = ch;
    }
    position++;

    // if we exceed buffer size we reallocate memory
    if (position >= bufsize) {
      bufsize += CSHELL_RL_BUFSIZE;
      buffer = realloc(buffer, bufsize);

      if (!buffer) {
        fprintf(stderr, "cshell: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }
  }
}

void cshell_loop(void) {
  char *line;
  // char **args;
  // int status;

  do {
    printf("> ");
    line = cshell_read_line();
    // args = chsell_split_line(line);
    // status = cshell_execute(args);

    free(line);
    // free(args);
  } while (1);
}

int main(void) {
  // run loop
  cshell_loop();
  return EXIT_SUCCESS;
}
