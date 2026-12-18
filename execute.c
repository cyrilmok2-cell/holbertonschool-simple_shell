#include "shell.h"

/**
 * execute_cmd - Forks and executes a single-word command
 * @line: The input command string
 * @prog_name: Name of the shell executable (argv[0])
 * @count: Command line counter for error messages
 *
 * Return: 0 on success, or error status
 */
int execute_cmd(char *line, char *prog_name, int count)
{
	pid_t child_pid;
	int status;
	char *argv[2];

	(void)count;
	argv[0] = line;
	argv[1] = NULL;

	child_pid = fork();
	if (child_pid == -1)
	{
		perror(prog_name);
		return (1);
	}
	if (child_pid == 0)
	{
		if (execve(argv[0], argv, environ) == -1)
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
