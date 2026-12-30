#include "main.h"

/*
 *Author: Chillexy Steven
 *Program: WinMingle Community C Training
 *Description: implements necessary helper functions needed for our simple_shell
 *projects
 */

/*STRLEN CUSTOM IMPLEMENTATION*/
int _strlen(char *str)
{
	int i = 0;
	while (str[i])
		i++;
	return (i);
}

/*__END__OF__STRLEN__IMPLEMENTATION*/

/*converts an integer to a string*/
void str(long int n, char *s)
{
	long int i = 0, size = 0, len;
	long int digit;
	char form;
	char c;
	if (n == 0)
	{
		s[0] = '0';
		s[1] = '\0';
		return;
	}
	while (n > 0) /* for every int we convert each to a char*/
	{
		digit = n % 10;
		form = '0' + digit; /* converts an int to a char */
		s[i] = form;
		n /= 10;
		i++;
	}
	s[i] = '\0';
	i = 0;
	while (s[size])
		size++;
	len = size - 1;
	/* because evry int was converted to a char in a reversed format we get
	 *			 * them back into its original form by printing
	 *them back from the
	 *							 * reversed form
	 *again*/
	while (i < len)
	{
		c = s[i];
		s[i] = s[len];
		s[len] = c;
		i++;
		len--;
	}
}
/*__end__of__int__to__string__convertion__*/

/*SHELL PROCESS ID HELPER_FUNCTION*/
int exec_command(char *dir, char *command[])
{
	int status;
	extern char **environ;
	pid_t pid;
	pid = fork();
	if (pid == -1) /* if process failed */
	{
		perror("");
		_exit(EXIT_FAILURE);
	}
	else if (pid == 0) /* child process */
	{
		if (execve(dir, command, environ) == -1)
		{
			perror("");
			_exit(127);
		}
	}
	else /* parent process */
	{
		if (waitpid(pid, &status, 0) == -1)
		{
			perror("waitpid");
			return (1);
		}
		if (WIFEXITED(status))
			return (WEXITSTATUS(status));
	}
	return (1);
}

/*~_END__OF__SHELL__PROCESS_ID__FUNCTION__*/

/*alias_helper implementation*/
static alias *alias_head;
alias *find_alias(char *name) /*find an alias name implementation*/
{
	int i;
	alias *current = alias_head;
	while (current != NULL)
	{
		/*compare user name input with alis list*/
		i = 0;
		while (current->name[i] && name[i] &&
		       current->name[i] == name[i])
			i++;
		if (current->name[i] == name[i])
			return (current);
		current = current->next;
	}
	return (NULL);
}
/*create an alias function*/
int create_alias(char *name, char *value)
{
	int i;
	alias *current;
	alias *new_alias;
	char *new_value;
	current = find_alias(name);
	if (current != NULL)
	{
		/*update alias if the specified name already exist*/
		new_value = malloc(_strlen(value) + 1);
		if (new_value == NULL)
			return (-1);
		/*copy value to the new allocated memory*/
		i = 0;
		while (value[i])
		{
			new_value[i] = value[i];
			i++;
		}
		new_value[i] = '\0'; /*copied value contents to new_value*/
		free(current->value);
		current->value = new_value;
	}

	else
	{
		/*create new alias if specified name doesn't exist*/
		new_alias = malloc(sizeof(alias));
		if (new_alias == NULL)
			return (-1);

		new_alias->name = malloc(_strlen(name) + 1);
		if (new_alias->name == NULL)
		{
			free(new_alias);
			return (-1);
		}
		new_alias->value = malloc(_strlen(value) + 1);
		if (new_alias->value == NULL)
		{
			free(new_alias->name);
			free(new_alias);
			return (-1);
		}
		/*copy new strings to allocated memories*/
		i = 0;
		while (name[i])
		{
			new_alias->name[i] = name[i];
			i++;
		}
		new_alias->name[i] =
			'\0'; /*copied new name to new allocated name list*/

		i = 0;
		while (value[i])
		{
			new_alias->value[i] = value[i];
			i++;
		}
		new_alias->value[i] =
			'\0'; /*copied value to new allocated value list*/

		new_alias->next = alias_head;
		alias_head = new_alias;
	}
	return (0);
}

/*prints all alias implementation*/
void print_alias(void)
{
	alias *current;
	current = alias_head;

	while (current != NULL)
	{
		write(1, "alias", 5);
		write(1, " ", 1);
		write(1, current->name, _strlen(current->name));
		write(1, "=", 1);
		write(1, current->value, _strlen(current->value));
		write(1, "\n", 1);
		current = current->next;
	}
}
/*free aliases*/
void free_alias(void)
{
	alias *current;
	alias *next;
	current = alias_head;

	while (current != NULL)
	{
		next = current->next; /*save next nodes*/
		free(current->name);
		free(current->value);
		free(current);
		current = next;
	}
	alias_head = NULL;
}
/*__end__of__alias__helper__implementstion*/
