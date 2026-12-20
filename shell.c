
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
extern char **environ;

/**
 * main - Simple UNIX command line interpreter
 *
 * Return: 0 on success
 */
int main(void)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	char *args[64];
	char *token;
	pid_t pid;
	int status;
	int interactive = isatty(STDIN_FILENO);
	int i;

	while (1)
	{
		if (interactive)
		{
			printf("#cisfun$ ");
			fflush(stdout);
		}

		nread = getline(&line, &len, stdin);

		if (nread == -1)
		{
			if (interactive)
				printf("\n");
			break;
		}

		i = 0;
		token = strtok(line, " \t\n");

		while (token != NULL && i < 63)
		{
			args[i] = token;
			i++;
			token = strtok(NULL, " \t\n");
		}
		args[i] = NULL;

		if (i == 0)
			continue;

		pid = fork();

		if (pid == -1)
		{
			perror("fork");
			continue;
		}

		if (pid == 0)
		{
			execve(args[0], args, environ);
			perror(args[0]);
			_exit(127);
		}
		else
		{
			while (waitpid(pid, &status, 0) == -1)
			{
				if (errno != EINTR)
					break;
			}
		}
	}

	free(line);
	return (0);
}

