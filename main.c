#include "shell.h"

/**
 * main - Entry point for the simple shell
 * @ac: Argument count
 * @av: Argument vector
 *
 * Return: Always 0
 */
int main(int ac, char **av)
{
	char *line = NULL, *cmd;
	size_t len = 0;
	ssize_t nread;
	int count = 0;

	(void)ac;
	while (1)
	{
		count++;
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "($) ", 4);

		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (isatty(STDIN_FILENO))
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		cmd = strtok(line, " \t\n");
		if (cmd == NULL)
			continue;

		if (strcmp(cmd, "exit") == 0)
			break;

		execute_cmd(cmd, av[0], count);
	}
	free(line);
	return (0);
}
