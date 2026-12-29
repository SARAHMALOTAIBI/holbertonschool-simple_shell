#include "shell.h"

/**
 * main - entry point for simple shell 0.1
 * @ac: unused argument count
 * @av: argument vector
 *
 * Return: exit status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char *cmd;
	int status = 0;
	int line_num = 0;
	int interactive;

	(void)ac;
	interactive = isatty(STDIN_FILENO);

	while (1)
	{
		line = read_line(interactive);
		if (line == NULL)
			break;
		line_num++;
		cmd = trim_spaces(line);
		if (cmd != NULL && *cmd != '\0')
			status = execute_cmd(cmd, av[0], line_num);
		free(line);
		line = NULL;
	}

	return (status);
}
