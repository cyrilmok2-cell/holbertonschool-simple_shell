#include "shell.h"

/**
 * execute_cmd - Forks and executes a command with arguments
 * @args: Array containing command and its arguments
 * @prog_name: Name of the shell executable
 * @count: Command line counter
 *
 * Return: 0 on success, or error status
 */
int execute_cmd(char **args, char *prog_name, int count)
{
	pid_t child_pid;
	int status;

	(void)count;

	child_pid = fork();
	if (child_pid == -1)
	{
		perror(prog_name);
		return (1);
	}
	if (child_pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			perror(prog_name);
			exit(127);
		}
	}
	else
	{
		wait(&status);
	}
	return (0);
}
