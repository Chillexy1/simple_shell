#include "main.h"
/*
 *Author: Chillexy Steven
 *Program: WinMingle Community C Training
 *Description: simple shell main function
 */
int main(void)
{
	int i = 1, k = 0, count = 0, start = 0;
	int line_number = 0, own_memory = 0;
	char *cmd, *token, s[50];
	char **argv = NULL, *env_strings;
	extern char **environ;
	char *current_cmd;
	/*initialize memory ownership flag*/
	i = 0;
	while (environ[i])
		i++; /*length of environ entries*/
	env_strings = malloc(sizeof(*env_strings) * i);
	if (env_strings == NULL)
	{
		free(argv);
		exit(EXIT_FAILURE);
	}
	k = 0;
	while (k < i)
	{
		env_strings[k] = 0; /*initialize entries to 0*/
		k++;
	}
	/*__END__OF__OWNNERSHIP__INITIALLIZATION__FLAG*/
	while (1)
	{
		if (isatty(0)) /* if its an iteractive mode */
			write(1, "($) ", 4);
		cmd = my_getline(); /*COMMAND LINE ARGUMENT implementation*/
		if (cmd == NULL)
		{
			if (isatty(0))
				write(1, "\n", 1); /*CTRL + D implementaton*/
			/*environment ckean up process*/
			i = 0;
			while (environ[i])
			{
				if (env_strings[i])
					free(environ[i]);
				i++;
			}
			if (own_memory)
				free(environ);
			free(env_strings);
			free(argv);
			argv = NULL;
			/*__END__OF__ENVIRONMENT__CLEANUP__*/
			exit(EXIT_SUCCESS);
		}

		line_number++;
		str(line_number, s); /*converts linenumber to strings*/
		/* implement a varible that keeps track of how many argument the
		 * user inputed */
		i = 0;
		count = 0;
		while (cmd[i])
		{
			if (cmd[i] != ' ' && cmd[i] != '\n')
			{
				count++;
				while (cmd[i] != ' ' && cmd[i] != '\n' &&
				       cmd[i])
					i++;
			}
			i++;
		}
		argv = malloc(sizeof(*argv) *
			      (count + 1)); /* build our custom argv */
		if (argv == NULL)
		{
			perror("");
			exit(EXIT_FAILURE);
		}
		k = 0;
		start = 0;
		while (cmd[k]) /*command line argument*/
		{
			if (cmd[k] == ';')
			{
				cmd[k] = '\0';
				current_cmd = &cmd[start];
				i = 0;
				token = strtok(current_cmd, " \n");
				while (token)
				{
					argv[i] = token;
					token = strtok(NULL, " \n");
					i++;
				}
				argv[i] = NULL;
				if (i > 0)
				{
					simple_shell(i, argv, s, &env_strings,
						     &own_memory);
				}
				start = k + 1;
				cmd[k] = ';';
			}
			k++;
		}
		cmd[k] = '\0'; /*command line argument*/
		current_cmd = &cmd[start];
		i = 0;
		token = strtok(current_cmd, " \n");
		while (token)
		{
			argv[i] = token;
			token = strtok(NULL, " \n");
			i++;
		}
		argv[i] = NULL;
		if (i > 0)
		{
			simple_shell(i, argv, s, &env_strings, &own_memory);
		}
		if (argv[0] == NULL) /*empty command implementaton*/
		{
			free(argv);
			argv = NULL;
			continue;
		}
	}
	return (0);
}
