#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

char *find_command(char *command);
int execute_cmd(char **args, char *prog_name, int count);
void print_env(void);

#endif /* SHELL_H */
