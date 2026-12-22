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
	int status = 0;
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
		if (args[0] != NULL && strcmp(args[0], "exit") == 0)
		{
			free(args);
			break;
		}
		if (args[0] != NULL)
			status = execute_command(args, av[0], count);
		free(args);
	}
	free(line);
	return (status);
}
