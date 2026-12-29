#include "shell.h"

/**
 * main - entry point for simple shell 1.0
 * @ac: unused argument count
 * @av: argument vector
 *
 * Return: exit status of the last executed command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char **args = NULL;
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
		args = split_line(line);
		if (args != NULL && args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free_args(args);
			free(line);
			break;
		}
		if (args != NULL && args[0] != NULL && strcmp(args[0], "env") == 0)
		{
			print_env();
			status = 0;
		}
		else if (args != NULL && args[0] != NULL)
			status = execute_cmd(args, av[0], line_num);
		free_args(args);
		free(line);
		line = NULL;
	}

	return (status);
}
