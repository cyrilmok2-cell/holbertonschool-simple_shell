#include "shell.h"

/**
 * print_env - Prints the current environment
 *
 * Return: Nothing
 */
void print_env(void)
{
	char **env;

	for (env = environ; *env != NULL; env++)
		printf("%s\n", *env);
}
