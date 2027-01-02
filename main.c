#include "main.h"
/*
 *Author: Chillexy Steven
 *Program: WinMingle Community C Training
 *Description: simple shell main function
 */
int main(void)
{
	int i = 1, k = 0, count = 0, start = 0;
	int line_number = 0, own_memory = 0, shell_status = 0;
	char *cmd, *token, s[50];
	int and_operator = 0, or_operator = 0;
	char **argv = NULL, *env_strings;
	extern char **environ;
	char *current_cmd;
	pid_t shell_pid;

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
			free_alias();
			free(argv);
			argv = NULL;
			/*__END__OF__ENVIRONMENT__CLEANUP__*/
			exit(EXIT_SUCCESS);
		}

		line_number++;
		str(line_number, s); /*converts linenumber to strings*/
		/* implement a varible that keeps track of how many argument the
		 * user inputed */
		shell_pid = getpid();
		i = 0;
		count = 0;
		while (cmd[i])
		{
			if (cmd[i] != ' ' && cmd[i] != '\n')
			{
				count++; /*number of words in argument*/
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
		and_operator = 0;
		or_operator = 0;
		start = 0;
		while (cmd[k]) /*command line argument*/
		{
			if (cmd[k] == '#' &&
			    (k == 0 || cmd[k - 1] == ' ' ||
			     cmd[k - 1] == '\t')) /*implement # symbol that
						     comments out words*/
			{
				cmd[k] = '\0';
				break;
			}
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
					if ((!and_operator && !or_operator) ||
					    (and_operator &&
					     shell_status == 0) ||
					    (or_operator && shell_status != 0))
						shell_status = simple_shell(
							shell_pid,
							&shell_status, i, argv,
							s, &env_strings,
							&own_memory);
				}
				start = k + 1;
				and_operator = 0;
				or_operator = 0;
				cmd[k] = ';';
			}
			/*&& and || implementation*/
			/*&& imlementation*/
			if (cmd[k] == '&' &&
			    cmd[k + 1] == '&') /*&& comaparison*/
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
					if ((!and_operator && !or_operator) ||
					    (and_operator &&
					     shell_status == 0) ||
					    (or_operator && shell_status != 0))
						shell_status = simple_shell(
							shell_pid,
							&shell_status, i, argv,
							s, &env_strings,
							&own_memory);
				}
				and_operator = 1;
				or_operator = 0;
				start = k + 2;
				cmd[k] = '&';
			}
			/*__end__of__&&__implementation__*/
			/*|| implementation*/
			if (cmd[k] == '|' && cmd[k + 1] == '|') /*or operator*/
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
					if ((!or_operator && !or_operator) ||
					    (and_operator &&
					     shell_status == 0) ||
					    (or_operator && shell_status != 0))
						shell_status = simple_shell(
							shell_pid,
							&shell_status, i, argv,
							s, &env_strings,
							&own_memory);
				}
				or_operator = 1;
				and_operator = 0;
				start = k + 2;
				cmd[k] = '|';
			}
			/*__end__of__||__implementation__*/
			/*__end__of__&&__and__||__implementation__*/
			k++;
		}
		/*last command line argument*/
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
			if ((!and_operator && !or_operator) ||
			    (and_operator && shell_status == 0) ||
			    (or_operator && shell_status != 0))
				shell_status = simple_shell(
					shell_pid, &shell_status, i, argv, s,
					&env_strings, &own_memory);
		}
		free(argv);
		argv = NULL;
	}
	return (0);
}
