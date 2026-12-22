#include "main.h"

/**
 * build_path - builds a command path
 * @dir: directory from PATH
 * @command: command name
 *
 * Return: allocated command path
 */
char *build_path(char *dir, char *command)
{
	char *full_path;
	size_t len;

	len = strlen(dir) + strlen(command) + 2;
	full_path = malloc(len);
	if (full_path == NULL)
		return (NULL);
	sprintf(full_path, "%s/%s", dir, command);
	return (full_path);
}

/**
 * get_path_env - finds the value of PATH in the environment
 *
 * Return: the value of PATH, or NULL if PATH is not set
 */
static char *get_path_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
	}
	return (NULL);
}

/**
 * search_path - searches for a command in PATH
 * @command: command name
 *
 * Return: allocated path or NULL
 */
char *search_path(char *command)
{
	char *path, *copy, *dir, *full_path;
	char *start, *end;

	path = get_path_env();
	if (path == NULL)
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	start = copy;
	while (1)
	{
		end = strchr(start, ':');
		if (end != NULL)
			*end = '\0';
		dir = (start[0] == '\0') ? "." : start;
		full_path = build_path(dir, command);
		if (full_path == NULL)
		{
			free(copy);
			return (NULL);
		}
		if (access(full_path, X_OK) == 0)
		{
			free(copy);
			return (full_path);
		}
		free(full_path);
		if (end == NULL)
			break;
		start = end + 1;
	}
	free(copy);
	return (NULL);
}

/**
 * find_command - finds a command in PATH
 * @command: command to search
 *
 * Return: allocated path or NULL
 */
char *find_command(char *command)
{
	if (strchr(command, '/') != NULL)
	{
		if (access(command, F_OK) == 0)
			return (strdup(command));
		return (NULL);
	}
	return (search_path(command));
}

/**
 * execute_command - runs a command in a child process
 * @args: NULL-terminated array of arguments
 * @prog: name of the shell
 * @count: number of the current input line
 *
 * Return: exit status of command, or 127 if not found
 */
int execute_command(char **args, char *prog, unsigned int count)
{
	pid_t pid;
	int status = 0;
	char *command;

	command = find_command(args[0]);
	if (command == NULL)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", prog, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		free(command);
		return (1);
	}
	if (pid == 0)
	{
		execve(command, args, environ);
		perror(prog);
		_exit(127);
	}
	free(command);
	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
			return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
