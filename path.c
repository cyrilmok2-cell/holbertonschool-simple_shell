#include "shell.h"

/**
 * build_path - Builds a full command path
 * @directory: Directory to search
 * @command: Command name
 *
 * Return: Full path, or NULL on failure
 */
static char *build_path(char *directory, char *command)
{
	char *full_path;
	size_t length;

	length = strlen(directory) + strlen(command) + 2;
	full_path = malloc(length);
	if (full_path == NULL)
		return (NULL);

	snprintf(full_path, length, "%s/%s", directory, command);
	return (full_path);
}

/**
 * get_path - Finds the PATH environment variable
 *
 * Return: PATH value, or NULL if not found
 */
static char *get_path(void)
{
	char **env;

	for (env = environ; *env != NULL; env++)
	{
		if (strncmp(*env, "PATH=", 5) == 0)
			return (*env + 5);
	}

	return (NULL);
}

/**
 * find_command - Searches PATH for a command
 * @command: Command entered by the user
 *
 * Return: Full path if found, NULL otherwise
 */
char *find_command(char *command)
{
	char *path, *path_copy, *directory, *full_path;

	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) == 0)
			return (strdup(command));
		return (NULL);
	}

	path = get_path();
	if (path == NULL || path[0] == '\0')
		return (NULL);

	path_copy = strdup(path);
	if (path_copy == NULL)
		return (NULL);

	directory = strtok(path_copy, ":");
	while (directory != NULL)
	{
		full_path = build_path(directory, command);
		if (full_path == NULL)
		{
			free(path_copy);
			return (NULL);
		}

		if (access(full_path, X_OK) == 0)
		{
			free(path_copy);
			return (full_path);
		}

		free(full_path);
		directory = strtok(NULL, ":");
	}

	free(path_copy);
	return (NULL);
}

