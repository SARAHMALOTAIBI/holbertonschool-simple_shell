#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char *read_line(int interactive);
char **split_line(char *line);
int execute_cmd(char **args, char *prog_name, int line_num);
void free_args(char **args);

#endif /* SHELL_H */
