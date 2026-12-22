#include "main.h"

/**
 * main - Simple UNIX command line interpreter
 * @ac: number of arguments
 * @av: array of arguments
 *
 * Return: exit status of the last executed command
 */
int main(int ac, char **av)
{
	char *line = NULL, **args;
	size_t len = 0;
	unsigned int count = 0;
	int status = 0, builtin;
	int interactive = isatty(STDIN_FILENO);

	(void)ac;
	while (1)
	{
		if (interactive)
		{
			printf("#cisfun$ ");
			fflush(stdout);
		}
		if (getline(&line, &len, stdin) == -1)
		{
			if (interactive)
				printf("\n");
			break;
		}
		count++;
		args = parse_line(line);
		if (args == NULL)
		{
			perror(av[0]);
			continue;
		}
		builtin = handle_builtin(args, &status);
		if (builtin == 0)
			status = execute_command(args, av[0], count);
		free(args);
		if (builtin == 2)
			break;
	}
	free(line);
	return (status);
}
