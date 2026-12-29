#include "shell.h"

/**
 * print_exec_error - prints a shell error message matching sh style
 * @prog_name: shell executable name (argv[0])
 * @line_num: current command line number
 * @cmd: command string that failed
 */
static void print_exec_error(char *prog_name, int line_num, char *cmd)
{
	fprintf(stderr, "%s: %d: %s: not found\n", prog_name, line_num, cmd);
}

/**
 * execute_cmd - forks and executes a command using execve
 * @args: NULL-terminated argument array
 * @prog_name: shell executable name (argv[0])
 * @line_num: current command line number
 *
 * Return: exit status of the executed command
 */
int execute_cmd(char **args, char *prog_name, int line_num)
{
	pid_t pid;
	int status = 0;

	if (args == NULL || args[0] == NULL)
		return (0);

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}

	if (pid == 0)
	{
		execve(args[0], args, environ);
		print_exec_error(prog_name, line_num, args[0]);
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
