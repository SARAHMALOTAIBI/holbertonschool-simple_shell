#include "shell.h"

/**
 * execute_cmd - forks and executes a command with arguments and environ
 * @args: NULL-terminated argument vector
 * @prog_name: shell executable name (argv[0])
 * @line_num: current command line number
 *
 * Return: exit status of the child process, or 127 on exec failure
 */
int execute_cmd(char **args, char *prog_name, int line_num)
{
	pid_t pid;
	int status = 0;

	if (args == NULL || args[0] == NULL)
		return (0);

	fflush(stdout);
	fflush(stderr);

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}

	if (pid == 0)
	{
		execve(args[0], args, environ);
		fprintf(stderr, "%s: %d: %s: not found\n", prog_name, line_num, args[0]);
		fflush(stderr);
		_exit(127);
	}

	if (wait(&status) == -1)
	{
		perror("wait");
		return (1);
	}

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (0);
}
