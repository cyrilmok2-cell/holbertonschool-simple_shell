#include "shell.h"

/**
 * wait_for_child - Waits for a child process to finish
 * @child_pid: Process ID of the child
 * @status: Pointer to the child's status
 * @prog_name: Name of the shell executable
 *
 * Return: Child exit status or 1 on failure
 */
static int wait_for_child(pid_t child_pid, int *status, char *prog_name)
{
	if (waitpid(child_pid, status, 0) == -1)
	{
		perror(prog_name);
		return (1);
	}

	if (WIFEXITED(*status))
		return (WEXITSTATUS(*status));

	if (WIFSIGNALED(*status))
		return (128 + WTERMSIG(*status));

	return (1);
}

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
	int status, result;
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
		free(command_path);
		exit(126);
	}

	result = wait_for_child(child_pid, &status, prog_name);
	free(command_path);

	return (result);
}

