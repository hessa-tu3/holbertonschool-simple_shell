#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>

extern char **environ;

int execute_command(char **args, char *prog, unsigned int count);
char **parse_line(char *line);
int handle_builtin(char **args, int *status);
char *find_command(char *command);
char *build_path(char *dir, char *command);
char *search_path(char *command);
#endif /* MAIN_H */
