#ifndef MAIN_H
#define MAIN_H

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
/*alias shell prototype*/
typedef struct alias_type
{
	char *name;
	char *value;
	struct alias_type *next;
}alias;
alias *find_alias(char *name);
int create_alias(char *name, char *value);
void free_alias(void);
void print_alias(void);
/*__end__of__alias__declaration__*/
int simple_shell(pid_t shell_pid, int *shell_status, int argc, char *argv[], char line_number[], char **env_strings, int *memory);
char *my_getline(void);
int exec_command(char *dir, char *command[]);
int _strlen(char *str);
void str(long int n, char *s);
char **_strtok(char *str, char *delim);

#endif /* MAIN_H */
