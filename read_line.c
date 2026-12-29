#include "shell.h"

/**
 * read_line - reads a line from standard input
 * @interactive: non-zero if stdin is a terminal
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

/**
 * trim_spaces - trims leading and trailing spaces and tabs in place
 * @line: mutable null-terminated string
 *
 * Return: pointer to first non-whitespace character, or empty string
 */
char *trim_spaces(char *line)
{
	char *start = line;
	char *end;

	if (line == NULL)
		return (NULL);

	while (*start == ' ' || *start == '\t' || *start == '\r')
		start++;

	if (*start == '\0')
		return (start);

	end = start;
	while (*end != '\0')
		end++;
	end--;

	while (end > start && (*end == ' ' || *end == '\t' || *end == '\r'))
	{
		*end = '\0';
		end--;
	}

	return (start);
}
