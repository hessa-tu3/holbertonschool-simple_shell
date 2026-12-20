#include "main.h"

/**
 * parse_line - splits a line into an array of words
 * @line: the line read from the input
 *
 * Return: NULL-terminated array of words, or NULL if malloc fails
 */
char **parse_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (args == NULL)
		return (NULL);
	token = strtok(line, " \t\n");
	while (token != NULL)
	{
		args[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}
	args[i] = NULL;
	return (args);
}
