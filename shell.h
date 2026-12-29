#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char *read_line(int interactive);
char *trim_spaces(char *line);
int execute_cmd(char *cmd, char *prog_name, int line_num);

#endif /* SHELL_H */
