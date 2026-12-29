#include "shell.h"

/**
 * read_line - reads a single command line from standard input
 * @interactive: non-zero when stdin is a terminal
 *
 * Return: allocated line without trailing newline, or NULL on EOF
 */
char *read_line(int interactive)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;

	if (interactive)
		write(STDOUT_FILENO, "($) ", 4);

	nread = getline(&line, &len, stdin);
	if (nread == -1)
	{
		free(line);
		if (interactive)
			write(STDOUT_FILENO, "\n", 1);
		return (NULL);
	}

	if (nread > 0 && line[nread - 1] == '\n')
		line[nread - 1] = '\0';

	return (line);
}
