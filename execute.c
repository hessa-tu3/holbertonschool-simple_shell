#include "main.h"

/**
 * execute_command - runs a command in a child process
 * @args: NULL-terminated array: the program and its arguments
 * @prog: name of the shell, used in error messages
 *
 * Return: exit status of the command, or 1 on failure
 */
int execute_command(char **args, char *prog)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		perror(prog);
		_exit(127);
	}
	while (waitpid(pid, &status, 0) == -1)
	{
		if (errno != EINTR)
			return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
