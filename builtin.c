#include "main.h"

/**
 * print_env - prints the current environment, one variable per line
 */
static void print_env(void)
{
	int i;
	size_t len;

	for (i = 0; environ[i] != NULL; i++)
	{
		len = strlen(environ[i]);
		if (write(STDOUT_FILENO, environ[i], len) == -1)
			return;
		if (write(STDOUT_FILENO, "\n", 1) == -1)
			return;
	}
}

/**
 * handle_builtin - runs a built-in command if the line is one
 * @args: NULL-terminated array: the command and its arguments
 * @status: exit status of the last command, updated by the built-in
 *
 * Return: 0 if not a built-in, 1 if it was handled, 2 for exit
 */
int handle_builtin(char **args, int *status)
{
	if (args[0] == NULL)
		return (1);
	if (strcmp(args[0], "exit") == 0)
		return (2);
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		*status = 0;
		return (1);
	}
	return (0);
}
