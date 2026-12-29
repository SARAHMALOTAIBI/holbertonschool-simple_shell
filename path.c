#include "shell.h"

/**
 * get_path - gets the value of PATH from the environment
 *
 * Return: pointer to the value, or NULL if PATH is not set
 */
char *get_path(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * find_command - finds the full path of a command
 * @cmd: command typed by the user
 *
 * Return: allocated path, or NULL if the command does not exist
 */
char *find_command(char *cmd)
{
	char *path = get_path(), *full;
	struct stat st;
	size_t len;

	if (strchr(cmd, '/') != NULL)
		return (stat(cmd, &st) == 0 ? strdup(cmd) : NULL);
	while (path != NULL)
	{
		len = strcspn(path, ":");
		full = malloc(len + strlen(cmd) + 3);
		if (full == NULL)
			return (NULL);
		if (len == 0)
			sprintf(full, "./%s", cmd);
		else
			sprintf(full, "%.*s/%s", (int)len, path, cmd);
		if (stat(full, &st) == 0)
			return (full);
		free(full);
		path = path[len] == ':' ? path + len + 1 : NULL;
	}
	return (NULL);
}
