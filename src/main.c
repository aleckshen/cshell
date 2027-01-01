#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define CSHELL_RL_BUFSIZE 1024
#define CSHELL_TOK_BUFSIZE 64
#define CSHELL_TOK_DELIM " \t\r\n\a"

int cshell_cd(char **args);
int cshell_help(char **args);
int cshell_exit(char **args);

char *builtin_str[] = {
    "cd",
    "help",
    "exit",
};

int (*builtin_func[])(char **) = {
    &cshell_cd,
    &cshell_help,
    &cshell_exit,
};

int cshell_num_builtins() { return sizeof(builtin_func) / sizeof(char *); }

int cshell_cd(char **args) {
  if (args[1] == NULL) {
    fprintf(stderr, "cshell: expected argument to \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("cshell");
    }
  }

  return 1;
}

int cshell_help(char **args) {
  (void)args;
  int i;
  printf("welcome to aleck's cshell!\n");
  printf("\nthe following commands are builtin:\n");

  for (i = 0; i < cshell_num_builtins(); i++) {
    printf("- %s\n", builtin_str[i]);
  }

  printf("\nuse the man command for info on other programs\n");
  return 1;
}

int cshell_exit(char **args) {
  (void)args;
  return 0;
}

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

char **cshell_split_line(char *line) {
  int bufsize = CSHELL_TOK_BUFSIZE;
  int position = 0;
  char **tokens = malloc(sizeof(char *) * bufsize);
  char *token;

  if (!tokens) {
    fprintf(stderr, "cshell: allocation error\n");
    exit(EXIT_FAILURE);
  }

  token = strtok(line, CSHELL_TOK_DELIM);
  while (token != NULL) {
    tokens[position] = token;
    position++;

    if (position >= bufsize) {
      bufsize += CSHELL_TOK_BUFSIZE;
      tokens = realloc(tokens, bufsize * sizeof(char *));

      if (!tokens) {
        fprintf(stderr, "cshell: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }

    token = strtok(NULL, CSHELL_TOK_DELIM);
  }

  tokens[position] = NULL;
  return tokens;
}

char *cshell_read_line(void) {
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
