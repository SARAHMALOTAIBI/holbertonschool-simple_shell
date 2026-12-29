#include "shell.h"

/**
 * execute_cmd - forks and executes a command with arguments and environ
 * @args: NULL-terminated argument vector
 * @prog_name: shell executable name (argv[0])
 * @line_num: current command line number
 *
 * Return: exit status of the child process, or 127 if not found
 */
int execute_cmd(char **args, char *prog_name, int line_num)
{
	pid_t pid;
	int status = 0;
	char *path;

	path = find_command(args[0]);
	if (path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", prog_name, line_num, args[0]);
		return (127);
	}

	fflush(stdout);
	pid = fork();
	if (pid == -1)
	{
		free(path);
		perror("fork");
		return (1);
	}

	if (pid == 0)
	{
		execve(path, args, environ);
		fprintf(stderr, "%s: %d: %s: Permission denied\n",
			prog_name, line_num, args[0]);
		free(path);
		_exit(126);
	}

	free(path);
	if (wait(&status) == -1)
	{
		perror("wait");
		return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (0);
}
