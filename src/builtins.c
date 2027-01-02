#include "builtins.h"

#include <stdio.h>

#include <unistd.h>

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

int cshell_num_builtins(void) { return sizeof(builtin_func) / sizeof(char *); }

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
