#include "shell.h"

/**
 * read_input - Reads a command from standard input
 * @line: Buffer for the command
 * @len: Buffer size
 *
 * Return: 1 if input was read, 0 on EOF
 */
static int read_input(char **line, size_t *len)
{
	ssize_t nread;

	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "($) ", 4);

	nread = getline(line, len, stdin);
	if (nread == -1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "\n", 1);
		return (0);
	}
	return (1);
}

/**
 * tokenize - Splits a command into arguments
 * @line: Command entered by the user
 * @args: Array to store the arguments
 *
 * Return: Nothing
 */
static void tokenize(char *line, char **args)
{
	char *token;
	int i = 0;

	token = strtok(line, " \t\n");
	while (token != NULL && i < 63)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}
	args[i] = NULL;
}

/**
 * main - Entry point for the simple shell
 * @ac: Argument count
 * @av: Argument vector
 *
 * Return: Status of the last command
 */
int main(int ac, char **av)
{
	char *line = NULL;
	char *args[64];
	size_t len = 0;
	int count = 0;
	int status = 0;

	(void)ac;
	while (read_input(&line, &len))
	{
		count++;
		tokenize(line, args);

		if (args[0] == NULL)
			continue;

		if (strcmp(args[0], "exit") == 0)
			break;

		if (strcmp(args[0], "env") == 0)
		{
			print_env();
			continue;
		}

		status = execute_cmd(args, av[0], count);
	}
	free(line);
	return (status);
}

