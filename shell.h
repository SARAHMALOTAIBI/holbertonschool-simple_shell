#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

extern char **environ;

char *read_line(int interactive);
char *trim_spaces(char *line);
char **split_line(char *line);
void free_args(char **args);
int execute_cmd(char **args, char *prog_name, int line_num);
char *find_command(char *cmd);
void print_env(void);

#endif /* SHELL_H */
