#include "shell.h"

/**
 * execute_cmd - forks and runs a command with environ
 * @cmd: trimmed command path
 * @prog_name: shell executable name (argv[0])
 * @line_num: current command line number
 *
 * Return: exit status of the child process, or 127 on exec failure
 */
int execute_cmd(char *cmd, char *prog_name, int line_num)
{
	pid_t pid;
	int status = 0;
	char *argv[2];

	argv[0] = cmd;
	argv[1] = NULL;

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
		execve(cmd, argv, environ);
		fprintf(stderr, "%s: %d: %s: not found\n", prog_name, line_num, cmd);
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
