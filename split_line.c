#include "shell.h"

/**
 * split_line - splits a command line into arguments by whitespace
 * @line: mutable null-terminated command line
 *
 * Return: NULL-terminated array of argument pointers, or NULL on failure
 */
char **split_line(char *line)
{
	char **args, **tmp, *token;
	size_t bufsize = 64, i = 0;

	if (line == NULL)
		return (NULL);

	args = malloc(sizeof(char *) * bufsize);
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\r");
	while (token != NULL)
	{
		args[i++] = token;
		if (i >= bufsize - 1)
		{
			bufsize *= 2;
			tmp = realloc(args, sizeof(char *) * bufsize);
			if (tmp == NULL)
			{
				free(args);
				return (NULL);
			}
			args = tmp;
		}
		token = strtok(NULL, " \t\r");
	}
	args[i] = NULL;
	return (args);
}

/**
 * free_args - frees the argument pointer array allocated by split_line
 * @args: argument array to free
 */
void free_args(char **args)
{
	free(args);
}
