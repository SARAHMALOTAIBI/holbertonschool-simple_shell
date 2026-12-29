#include "shell.h"

/**
 * main - entry point for the simple shell
 * @ac: argument count
 * @av: argument vector
 *
 * Return: exit status of the last executed command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char *argv[2];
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
		if (line[0] != '\0')
		{
			argv[0] = line;
			argv[1] = NULL;
			status = execute_cmd(argv, av[0], line_num);
		}
		free(line);
		line = NULL;
	}

	return (status);
}
