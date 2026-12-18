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
	char *command_path;

	command_path = find_command(args[0]);
	if (command_path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			prog_name, count, args[0]);
		return (127);
	}

	child_pid = fork();
	if (child_pid == -1)
	{
		perror(prog_name);
		free(command_path);
		return (1);
	}
	if (child_pid == 0)
	{
		execve(command_path, args, environ);
		perror(args[0]);
		exit(126);
	}
	wait(&status);
	free(command_path);
	return (0);
}
