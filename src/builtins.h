#ifndef BUILTINS_H
#define BUILTINS_H

extern char *builtin_str[];
extern int (*builtin_func[])(char **);

int cshell_cd(char **args);
int cshell_help(char **args);
int cshell_exit(char **args);
int cshell_num_builtins(void);

#endif
