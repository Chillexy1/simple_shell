#include "main.h"
/*
 *Author: Chillexy Steven
 *Program: WinMingle Community C Training
 *Description: simple shell implementation
 */
int simple_shell(pid_t shell_pid, int *shell_status, int count, char *argv[],
		 char s[], char **env_strings, int *own_memory)
{
	int i = 1, k = 0, m = 0, l = 0, alias_start = 0, found_alias = 0;
	int path_count = 0, found = 0, found_env = 0, alias_len = 0;
	int status = 0, set = 0, pwd_index = 0, oldpwd_index = 0;
	char *token, *env = "PATH", **alias_argv, *alias_argv_cpy;
	char *terminate = "exit", *path, *path_cpy, *terminal = "env";
	char **dir, **shell, **new_env, **unsetenv, *alias_value;
	char *error = ": No such file or directory\n", echo_str[20];
	int echo_variable = 0, pid_variable = 0, env_var = 0;
	int found_variable = 0, setenv = 0, unset_var = 0, unset = 0;
	extern char **environ;
	int setenv_len, env_len = 0, found_unset = 0, unset_len = 0;
	int cd_count = 0, found_cd_arg = 0, home_cd = 0, alias_cmd = 0;
	char *setenv_content, *old_memory, *new_env_string;
	char *cwd, *home = NULL, *oldpwd, *alias_name, *echo_env;
	alias *current;
	(void)env_var;
	(void)echo_env;
	/*echo implementation*/
	i = 1;
	env_var = 0;
	while (argv[i])
	{
		k = 0;
		echo_variable = 0;
		while (argv[i][k] && "$?"[k] && argv[i][k] == "$?"[k])
			k++;
		l = 0;
		pid_variable = 0;
		while (argv[i][l] && "$$"[l] &&
		       argv[i][l] == "$$"[l]) /*pid variable comparison*/
			l++;
		if (argv[i][l] == "$$"[l])
		{
			pid_variable = 1; /*pid variable comparison found*/
			break;
		}
		if (argv[i][k] == "$?"[k])
		{
			echo_variable = 1;
			break;
		}
		k = 0;
		if (argv[i][0] == '$' && argv[i][1] != '?' &&
		    argv[i][1] != '$') /*$var implementation process*/
		{
			env_var = 1;
			k = 1;
			while (argv[i][k])
			{
				k++;
			}
			echo_env = malloc(sizeof(*echo_env) * (k + 1));
			if (echo_env == NULL)
				return (-1);
			l = 1;
			m = 0;
			while (argv[i][l])
			{
				echo_env[m] =
					argv[i][l]; /*copy the word we want to
						       search in environ for*/
				m++;
				l++;
			}
			echo_env[m] = '\0';
			break;
		}
		i++;
	}

	if (pid_variable) /*implement condition if pid variable found*/
	{
		str(shell_pid, echo_str);
		argv[i] = echo_str;
	}
	if (env_var) /*search for echo_env in environ;*/
	{
		k = 0;
		while (environ[k])
		{
			m = 0;
			while (environ[k][m] && echo_env[m] &&
			       environ[k][m] == echo_env[m])
				m++;
			if (environ[k][m] == '=' && echo_env[m] == '\0')
			{
				l = 0;
				while (environ[k][l] !=
				       '=') /*length of environ = symbol of
					       choice */
				{
					l++;
				}
				argv[i] = environ[k] + l + 1;
			}
			k++;
		}
		free(echo_env);
	}
	if (echo_variable)
	{
		str(*shell_status,
		    echo_str); /*converts integer number to a string*/
		argv[i] = echo_str;
	}
	/*__end__of__echo__implementation__*/
	/*alias implementation*/
	i = 0;
	while (argv[0][i] && "alias"[i] && argv[0][i] == "alias"[i])
		i++;
	if (argv[0][i] == "alias"[i])
		alias_cmd = 1;
	if (alias_cmd && count == 1)
	{
		print_alias();
		return (0);
	}
	else if (alias_cmd && count > 1)
	{
		i = 1;
		if (argv[i])
		{
			alias_start = 0;
			while (argv[i][alias_start] &&
			       argv[i][alias_start] != '=')
				alias_start++;
			if (argv[i][alias_start] != '=')
				return (-1);
			if (argv[i][alias_start + 1] == '=' ||
			    argv[i][alias_start + 1] == '\0')
				return (-1);
			/*implemwnt alias name creation */
			alias_name =
				malloc(sizeof(*alias_name) * (alias_start + 1));
			if (alias_name == NULL)
				return (-1); /*mallock failure
	   check*/
			l = 0;
			while (argv[i][l] != '=')
			{
				alias_name[l] = argv[i][l]; /*copy first
			   word before the
							       '=' to
			   alias_nane variable*/
				l++;
			}
			alias_name[l] = '\0';
			/*__end__of__alias__name__creation__*/
			/*implement alias_variable*/
			k = alias_start + 1;
			alias_len = 0;
			while (argv[i][k])
			{
				alias_len++;
				k++;
			}
			i++; /*move to next arg*/
			while (argv[i])
			{
				alias_len++;
				k = 0;
				while (argv[i][k])
				{
					alias_len++;
					k++;
				}
				i++;
			}
			/*copy variable contents*/
			alias_value =
				malloc(sizeof(*alias_value) * (alias_len + 1));
			if (alias_value == NULL)
			{
				free(alias_name);
				return (-1);
			}
			i = 1;
			l = 0;
			k = alias_start + 1;
			while (argv[i][k])
			{
				alias_value[l] =
					argv[i][k]; /*copy first content
						       of argv[1]*/
				k++;
				l++;
			}
			i++; /*move to next argument*/
			while (argv[i])
			{
				alias_value[l] = ' '; /*add spaces for every new
							 arg worda*/
				l++;
				k = 0;
				while (argv[i][k])
				{
					alias_value[l] =
						argv[i][k]; /*copy second
							       content of
							       argv*/
					l++;
					k++;
				}
				i++;
			}
			alias_value[l] = '\0';
			if (create_alias(alias_name, alias_value) == -1)
			{
				free(alias_name);
				free(alias_value);
				return (-1);
			}
			free(alias_name);
			free(alias_value);
			return (0);
			/*__end__of__variable__copying__logic__*/
			/*__end__of__alias__variable__implementation!_*/
		}
	}
	/*__END__OF__ALIAS__IMPLEMENTATION__*/
	/* implemnet the env button */
	k = 0;
	found_env = 0;
	while (k < count)
	{
		i = 0;
		while (argv[k][i] == terminal[i] && argv[k][i] &&
		       terminal[i]) /*compare strings equality*/
			i++;
		if (argv[k][i] == terminal[i])
		{
			if (count != 1)
			{
				break;
			}
			found_env = 1;
			l = 0;
			while (environ[l])
			{
				write(1, environ[l], _strlen(environ[l]));
				write(1, "\n", 1);
				l++;
			}
		}
		break;
		k++;
	}
	/*____end___of___env___implementation___*/
	/* implement the exit function */
	i = 0;
	while (i < count)
	{
		k = 0;
		while (argv[i][k] == terminate[k] && argv[i][k] && terminate[k])
			k++;
		if (argv[i][k] == terminate[k]) /*if exit comparison is true*/
		{
			if (count == 2) /*implement exit status*/
			{
				k = 0;
				while (argv[i + 1][k])
				{
					if (argv[i + 1][k] >= '0' &&
					    argv[i + 1][k] <= '9')
					{
						status = status * 10 +
							 (argv[i + 1][k] - '0');
					}
					k++;
				}
				/*enviroment clean up process*/
				l = 0;
				while (environ[l])
				{
					if ((*env_strings)[l])
						free(environ[l]);
					l++;
				}
				if (*own_memory)
					free(environ);
				free(*env_strings);
				free(argv);
				free_alias();
				/*__END__OF__ENVIRONMENT__CLEANUP__*/
				exit(status);
			}
			/*enviroment clean up process for exit
			 * without a status value*/
			l = 0;
			while (environ[l])
			{
				if ((*env_strings)[l])
					free(environ[l]);
				l++;
			}
			if (*own_memory)
				free(environ);
			free(*env_strings);
			free(argv);
			free_alias();
			/*__END__OF__ENVIRONMENT__CLEANUP__*/
			exit(EXIT_SUCCESS);
		}
		i++;
	}
	/*___end___of___exit____function___*/
	if (found_env) /* this block also includes the env
			  implementation cause wthout it we get
			  double output of the environment*/
	{
		return (0);
	}
	/*setenv, cd  and unset implementaton*/
	i = 0;
	k = 0;
	found_cd_arg = 0;
	cd_count = 0;
	home_cd = 0;
	l = 0;
	m = 0;
	unset = 0;
	unset_var = 0;
	while (i < count)
	{
		while (argv[0][k] && "setenv"[k] &&
		       argv[0][k] == "setenv"[k]) /*compare arguments
						     to setenv
						     string*/
			k++;
		while (argv[0][m] && "unsetenv"[m] &&
		       argv[0][m] == "unsetenv"[m]) /*compare
						       arguments to
						       unsetenv
						       strings*/
			m++;
		while (argv[0][l] && "cd"[l] &&
		       argv[0][l] == "cd"[l]) /*cd built in
						 comparison*/
			l++;
		set = 0;
		setenv = 0;
		if (argv[0][k] == '\0' &&
		    "setenv"[k] == '\0') /*checks if string matches
					    with argument*/
		{
			setenv = 1;	/*represents setenv matches
					   first argument*/
			if (count != 3) /*check if wrong arguments are
					   paased*/
			{
				set = 1;
				break;
			}
		}
		else if (argv[0][l] == '\0' &&
			 "cd"[l] == '\0') /*cd implementation
					     and continuation at
					     line 440*/
		{
			found_cd_arg = 1;
			if (count > 2)
			{
				cd_count = 1;
				break;
			}
			else if (count == 1)
			{
				home_cd = 1;
				break;
			}
		}
		else if (argv[0][m] == '\0' &&
			 "unsetenv"[m] == '\0') /*check if unsetenv
						   matches with
						   argument*/
		{
			unset_var = 1;
			if (count != 2)
			{
				unset = 1;
				break;
			}
		}
		i++;
	}
	if (unset_var && !unset) /*condition to take if unsetenv
				    correspond with argv[0]*/
	{
		/*loop through environ and compare it with
		 * unsetenv variable*/
		l = 0;
		found_unset = 0;
		env_len = 0;
		while (environ[l])
		{
			/*compare environ with unsetenv
			 * variable*/
			i = 0;
			while (environ[l][i] && argv[1][i] &&
			       environ[l][i] == argv[1][i])
				i++;
			if (environ[l][i] == '=' && argv[1][i] == '\0')
			{
				found_unset = 1;
				unset_len = env_len;
				break;
			}
			/*__end__of__comparison__between__unsetenv__and__environ__*/
			env_len++;
			l++;
		}
		/*end__of__unsetenv__environ__loop__serach__*/
	}
	if (found_unset && unset_var && !unset)
	{
		/*process to allocate enough memory for the
		 * pointer of char*/
		k = 0;
		while (environ[k])
			k++;
		unsetenv = malloc(sizeof(*unsetenv) * (k + 1));
		if (unsetenv == NULL)
		{
			exit(EXIT_FAILURE);
		}
		new_env_string = malloc(sizeof(*new_env_string) * k);
		if (new_env_string == NULL)
		{
			free(unsetenv);
			exit(EXIT_FAILURE);
		}
		/*end__of__pointer__char__memory__allocation__*/
		if ((*env_strings)[unset_len])
			free(environ[unset_len]);
		k = 0;
		m = 0;
		while (environ[k])
		{
			if (k == unset_len)
			{
				k++;
				continue;
			}
			unsetenv[m] = environ[k];
			new_env_string[m] = (*env_strings)[k];
			m++;
			k++;
		}
		unsetenv[m] = NULL;
		if (*own_memory)
			free(environ);
		free(*env_strings);
		environ = unsetenv;
		*env_strings = new_env_string;
		*own_memory = 1;
		return (0);
	}
	else if (!found_unset && unset_var && !unset)
	{
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, s, _strlen(s));
		write(2, ": ", 2);
		write(2, "Error", 5);
		write(2, ": ", 2);
		write(2, argv[1], _strlen(argv[1]));
		write(2, ": ", 2);
		write(2, "Invalid environment", _strlen("invalid environment"));
		write(1, "\n", 1);
		return (1);
	}
	if (unset) /*error message if unsetenv arguments not
		      met*/
	{
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, s, _strlen(s));
		write(2, ": ", 2);
		write(2, "Usage", _strlen("Usage"));
		write(2, ": ", 2);
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, "VARIABLE", _strlen("VARIABLE"));
		write(1, "\n", 1);
		return (1);
	}
	if (setenv && !set) /*condition if argument matches
			       setenv and count is == 3*/
	{
		/*loop through environ*/
		l = 0;
		found_variable = 0;
		while (environ[l])
		{
			/*search for comparison between environ
			 * and argv[2]*/
			k = 0;
			while (environ[l][k] && argv[1][k] &&
			       environ[l][k] == argv[1][k])
				k++;
			if (environ[l][k] == '=' &&
			    argv[1][k] == '\0') /*if comparison
						   matches the
						   available environ
						   strings*/
			{
				found_variable = 1;
				break;
			}
			l++;
		}
		/*__end__of__comparison__search__*/
	}
	if (found_variable && setenv && !set) /*condition if argumments matches
						 environ variable*/
	{
		/*implement condition if setenv variable matches
		 * with argv[1]*/
		setenv_len = (_strlen(argv[1]) + _strlen(argv[2]) +
			      2); /*length of new strings*/
		setenv_content = malloc(sizeof(*setenv_content) * setenv_len);
		if (setenv_content == NULL)
		{
			exit(EXIT_FAILURE);
		}
		/*allocation process of new string*/
		k = 0;
		while (argv[1][k])
		{
			setenv_content[k] = argv[1][k]; /*allocate argv[1]*/
			k++;
		}
		setenv_content[k] = '='; /*concatenates '=' to
					    the new memory*/
		k++;
		m = 0;
		while (argv[2][m]) /*concat argv[2]/value to the
				      new allocated memory*/
		{
			setenv_content[k + m] = argv[2][m];
			m++;
		}
		setenv_content[k + m] = '\0';
		old_memory = environ[l];
		if ((*env_strings)[l])
			free(old_memory);
		environ[l] = setenv_content; /*make the old memory
						points to the new
						allocated memory*/
		/*__end__of__new_string__allocation*/
		(*env_strings)[l] = 1;
		return (0);
	}
	/*__end_of_setenv__variable__match__implementation__*/
	else if (!found_variable && setenv &&
		 !set) /*create new variable with value if
			  varible not found in environment*/
	{
		setenv_len = (_strlen(argv[1]) + _strlen(argv[2]) +
			      2); /*length of new strings*/
		setenv_content = malloc(sizeof(*setenv_content) * setenv_len);
		if (setenv_content == NULL)
		{
			exit(EXIT_FAILURE);
		}
		/*allocation process of new string*/
		k = 0;
		while (argv[1][k])
		{
			setenv_content[k] = argv[1][k]; /*allocate argv[1]*/
			k++;
		}
		setenv_content[k] = '='; /*concatenates '=' to
					    the new memory*/
		k++;
		m = 0;
		while (argv[2][m]) /*concat argv[2]/value to the
				      new allocated memory*/
		{
			setenv_content[k + m] = argv[2][m];
			m++;
		}
		setenv_content[k + m] = '\0';
		/*__end__of__new_string__allocation*/
		/*expand environ to accomodate new pointer*/
		l = 0;
		env_len = 0;
		while (environ[l])
		{
			env_len++; /*number of environ
				      elements*/
			l++;
		}
		new_env = malloc(sizeof(*new_env) * (env_len + 2));
		if (new_env == NULL)
		{
			free(setenv_content);
			exit(EXIT_FAILURE);
		}
		new_env_string =
			malloc(sizeof(*new_env_string) *
			       (env_len + 1)); /*new memory ownership array*/
		if (new_env_string == NULL)
		{
			free(setenv_content);
			free(new_env);
			exit(EXIT_FAILURE);
		}
		i = 0;
		/*allocates environ to new_env*/
		while (environ[i])
		{
			new_env[i] = environ[i];
			i++;
		}
		new_env[i] = setenv_content; /*concatenate the newly
						allocated stings*/
		new_env[i + 1] = NULL;
		i = 0;
		while (i < env_len)
		{
			new_env_string[i] = (*env_strings)[i]; /*copies
							       ownership
							       flag*/
			i++;
		}
		new_env_string[i] = 1;
		if (*own_memory)
			free(environ);
		free(*env_strings);
		environ = new_env; /*make environ points to the
				      new allocated pointer*/
		*env_strings = new_env_string;
		*own_memory = 1;
		/*__end__of__expansion__*/
		return (0);
	}
	if (set) /*error output if wrong setenv
	    arguments are passed*/
	{
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, s, _strlen(s));
		write(2, ": ", 2);
		write(2, "Usage", _strlen("Usage"));
		write(2, ": ", 2);
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, "VARIABLE", _strlen("VARIABLE"));
		write(2, ": ", 2);
		write(2, "VALUE", _strlen("VALUE"));
		write(1, "\n", 1);
		return (1);
	}
	/*__end__of__setenv__and__unsetenv__implementation*/
	/*implement the built in command cd*/
	if (found_cd_arg && !cd_count &&
	    !home_cd) /*implement cd right arguments*/
	{
		i = 0;
		while (argv[1][i] && "-"[i] && argv[1][i] == "-"[i])
			i++;
		if (argv[1][i] == "-"[i]) /*cd "-" implementation*/
		{
			/*loop through environ and locate
			 * OLDPWD*/
			k = 0;
			while (environ[k])
			{
				i = 0;
				while (environ[k][i] == "OLDPWD"[i])
					i++;
				if (environ[k][i] == '=' && "OLDPWD"[i] == '\0')
				{
					oldpwd_index = k;
					oldpwd = environ[k] +
						 _strlen("OLDPW"
							 "D") +
						 1;
					break;
				}
				k++;
			}
			/*__END__OF__OLDPWD__SEARCH*/
			i = 0;
			while (environ[i])
			{
				k = 0;
				while (environ[i][k] == "PWD"[k]) /*look
				    for the environment PWD to update
				    its value in environ*/
					k++;
				if (environ[i][k] == '=' && "PWD"[k] == '\0')
				{
					pwd_index = i;
					break;
				}
				i++;
			}
			/*__END__OF__PWD__SEARCH__*/
			/*update the OLDPWD  environment
			 * variable
			 */
			cwd = getcwd(NULL, 0); /*get current woeking
						  directory*/
			if (cwd == NULL)
			{
				perror("getcwd");
				return (1);
			}
			if (chdir(oldpwd) == -1) /*check if change to
						    directory failed*/
			{
				perror("failed to change to "
				       "directory");
				return (1);
			}

			/*update PWD to OLDPWD*/
			setenv_len = (_strlen("PWD") + _strlen(oldpwd) +
				      2); /*length of new strings*/
			setenv_content =
				malloc(sizeof(*setenv_content) * setenv_len);
			if (setenv_content == NULL)
			{
				free(cwd);
				return (1);
			}
			/*allocate OLDPWD to PWD*/
			l = 0;
			while ("PWD"[l])
			{
				setenv_content[l] = "PWD"[l]; /*first
								 allocate
								    PWD*/
				l++;
			}
			setenv_content[l] = '='; /*concatenates '=' to
						    the new_ memory*/
			l++;
			m = 0;
			while (oldpwd[m]) /*concat cwd value to
					     the new allocated
					     memory*/
			{
				setenv_content[l + m] = oldpwd[m];
				m++;
			}
			setenv_content[l + m] = '\0';
			old_memory = environ[pwd_index]; /*save old memory
						    to be freed later to
						    save memory leaks*/
			if ((*env_strings)[pwd_index])	 /*index
						    where old
						    memory(OLDPWD)
						    is located*/
				free(old_memory);
			environ[pwd_index] = setenv_content; /*make the old
							memory points to the
							new allocated
							memory*/
			(*env_strings)[pwd_index] = 1;
			/*__end__of__PWD__update*/
			/*update OLDPWD to cwd*/

			setenv_len = (_strlen("OLDPWD") + _strlen(cwd) +
				      2); /*length of new strings*/
			setenv_content =
				malloc(sizeof(*setenv_content) * setenv_len);
			if (setenv_content == NULL)
			{
				free(cwd);
				return (1);
			}
			k = 0;
			while ("OLDPWD"[k])
			{
				setenv_content[k] =
					"OLDPWD"[k]; /*first allocate
							OLDPWD
							variable*/
				k++;
			}
			setenv_content[k] = '='; /*concatenates '=' to
						    the new memory*/
			k++;
			m = 0;
			while (cwd[m]) /*concat cwd value to the
					  new allocated memory*/
			{
				setenv_content[k + m] = cwd[m];
				m++;
			}
			setenv_content[k + m] = '\0';
			old_memory = environ[oldpwd_index]; /*save
						    old    memory to be
						    freed    later to
						    save memory
						    leaks*/
			if ((*env_strings)[oldpwd_index])   /*index
					       where old
					       memory(OLDPWD) is
					       located*/
				free(old_memory);
			environ[oldpwd_index] = setenv_content; /*make the old
							memory points to the new
							allocated memory*/
			(*env_strings)[oldpwd_index] = 1;
			/*__end__of__cwd__allocation*/
			free(cwd);
			/*_END_OF_ENVIRONMENT_UPDATE_IMPLIMENTATION_*/
			return (0);
		}
		if (access(argv[1], X_OK) ==
		    -1) /*error message if second argument to
			   cd is not executable*/
		{
			write(2, argv[0], _strlen(argv[0]));
			write(2, ": ", 2);
			write(2, s, _strlen(s));
			write(2, ": ", 2);
			write(2, argv[0], _strlen(argv[0]));
			write(2, ": ", 2);
			write(2, argv[1], _strlen(argv[1]));
			write(2, ": ", 2);
			write(2, "no such file or directory",
			      _strlen("no such file or "
				      "directory"));
			write(1, "\n", 1);
			return (1);
		}
		if (chdir(argv[1]) == -1) /*change to directory also
					     check if action failed*/
		{
			perror("failed to change to directory");
			return (1);
		}
		/*update the environment variable PWD */
		cwd = getcwd(NULL, 0); /*get current working directory*/
		if (cwd == NULL)
		{
			perror("getcwd");
			return (1);
		}
		i = 0;
		while (environ[i])
		{
			k = 0;
			while (environ[i][k] == "PWD"[k]) /*look for the
							     environment PWD to
							     update its value in
							     environ*/
				k++;
			if (environ[i][k] == '=' && "PWD"[k] == '\0')
			{
				break;
			}
			i++;
		}
		setenv_len = (_strlen("PWD") + _strlen(cwd) +
			      2); /*length of new strings*/
		setenv_content = malloc(sizeof(*setenv_content) * setenv_len);
		if (setenv_content == NULL)
		{
			free(cwd);
			return (1);
		}
		/*allocation process of new string*/
		k = 0;
		while ("PWD"[k])
		{
			setenv_content[k] = "PWD"[k]; /*first allocate PWD*/
			k++;
		}
		setenv_content[k] = '='; /*concatenates '=' to
					    the new memory*/
		k++;
		m = 0;
		while (cwd[m]) /*concat cwd value to the new
				      allocated memory*/
		{
			setenv_content[k + m] = cwd[m];
			m++;
		}
		setenv_content[k + m] = '\0';
		old_memory = environ[i]; /*save old memory to
					    and free later to
					    save memory leaks*/
		if ((*env_strings)[i])	 /*index where old
					    memory(PWD) was
					       located*/
			free(old_memory);
		environ[i] = setenv_content; /*make the old
					memory points to the new
					allocated memory*/
		(*env_strings)[i] = 1;
		/*__end__of__new_string__allocation*/
		free(cwd);
		/*_END_OF_ENVIRONMENT_UPDATE_IMPLIMENTATION_*/
		return (0);
	}
	if (home_cd) /*implement cd condition if arguments
			contains only cd by defaulting to HOME
			directory*/
	{
		i = 0;
		while (environ[i]) /*loop through environ to get
				      the HOME value*/
		{
			k = 0;
			while (environ[i][k] == "HOME"[k])
				k++;
			if (environ[i][k] == '=' && "HOME"[k] == '\0')
			{
				home = environ[i] + 5; /*HOME path from
							  environ*/
				break;
			}
			i++;
		}
		if (chdir(home) == -1) /*changed directory to HOME*/
		{
			perror("chdir failed");
			return (1);
		}
		return (0);
	}
	if (cd_count) /*handle condition if cd arguments is more
			 than
			 2*/
	{
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, s, _strlen(s));
		write(2, ": ", 2);
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, "too many arguments", _strlen("too many arguments"));
		write(1, "\n", 1);

		return (1);
	}
	/*__END__OF__CD__IMPLEMENTATION__*/
	/* extract path from environ */
	i = 0;
	k = 0;
	while (environ[i])
	{
		while (environ[i][k] == env[k])
		{
			k++;
			if (environ[i][k] == env[k])
			{
				path = environ[i] + 5;
				break;
			}
		}
		i++;
	}
	/*____end___of__path___extraction_____*/
	/* process to get the number of directories in
	 * the path folder
	 */
	i = 0;
	path_count = 0;
	while (path[i] != '\0')
	{
		if (path[i] == ':')
		{
			path_count++;
		}
		i++;
		if (path[i] == '\0')
			path_count++;
	}
	/*__end__of___process___*/
	path_cpy = malloc(sizeof(*path_cpy) * (_strlen(path) + 1));
	if (path_cpy == NULL)
	{
		perror("");
		exit(EXIT_FAILURE);
	}
	/* manually copy path strings to path_cpy */
	i = 0;
	k = 0;
	while (path[i])
	{
		path_cpy[k] = path[i];
		k++;
		i++;
	}
	path_cpy[k] = '\0';
	/*___end___of___path___copy___*/
	/* tokenize the path */
	dir = malloc(sizeof(*dir) * (path_count + 1));
	if (dir == NULL)
	{
		perror("");
		free(path_cpy);
		exit(EXIT_FAILURE);
	}
	token = strtok(path_cpy, ":");
	i = 0;
	while (token)
	{
		dir[i] = token;
		token = strtok(NULL, ":");
		i++;
	}
	dir[i] = NULL; /*gotten paths directory*/
	/*___end____of___tokenization___*/
	shell = malloc(sizeof(*shell) * (path_count + 2));
	if (shell == NULL)
	{
		perror("");
		free(path_cpy);
		free(dir);
		exit(EXIT_FAILURE);
	}
	/* implement condition if first command does not
	 * contain a slash(/) */
	/*implement alias shell execution*/
	current = find_alias(argv[0]);
	while (current != NULL)
	{
		found_alias = 0;
		i = 0;
		while (current->name[i] && argv[0][i] &&
		       current->name[i] == argv[0][i])
			i++;
		i = 0;
		while (current->value[i] && "exit"[i] &&
		       current->value[i] == "exit"[i])
			i++;
		if (current->value[i] == "exit"[i])
		{
			if (*own_memory)
				free(environ);
			free(*env_strings);
			free(argv);
			free(path_cpy);
			free(dir);
			free(shell);
			free_alias();
			exit(EXIT_SUCCESS); /*exit implementation inside
					       the alias function*/
		}
		if (current->name[i] == argv[0][i])
		{
			k = 0;
			alias_len = 0; /*use this to get how many words
					  are in each alias value*/
			while (current->value[k] != '\0')
			{
				if (current->value[k] == ' ')
					alias_len++;
				k++;
				if (current->value[k] == '\0')
					alias_len++;
			}
			alias_argv =
				malloc(sizeof(*alias_argv) * (alias_len + 1));
			if (alias_argv == NULL)
			{
				return (-1);
			}
			alias_argv_cpy = malloc(sizeof(*alias_argv_cpy) *
						(_strlen(current->value) + 1));
			if (alias_argv_cpy == NULL)
			{
				free(alias_argv);
				return (-1);
			}
			/*copy current->value to alias_argv_cpy*/
			i = 0;
			while (current->value[i])
			{
				alias_argv_cpy[i] = current->value[i];
				i++;
			}
			alias_argv_cpy[i] = '\0';
			/*__end__of__alias__copying__*/
			/**tokenize alias_argv_cpy*/
			token = strtok(alias_argv_cpy, " ");
			i = 0;
			while (token)
			{
				alias_argv[i] = token;
				token = strtok(NULL, " ");
				i++;
			}
			alias_argv[i] = NULL;
			/*__end__of__alias__argv__cpy__tokenization__*/
			/*execution implementation*/
			i = 0;
			while (dir[i])
			{
				shell[i] = malloc(sizeof(*shell[i]) *
						  (_strlen(dir[i]) +
						   _strlen(alias_argv[0]) + 2));
				if (shell[i] == NULL)
				{
					free(path_cpy);
					free(dir);
					free(shell);
					free(alias_argv_cpy);
					free(alias_argv);
					return (-1);
				}
				l = 0;
				m = 0;
				while (dir[i][m])
				{
					shell[i][l] = dir[i][m]; /*concate each
								    path first*/
					m++;
					l++;
				}
				shell[i][l] = '/'; /*concate / to each path
						      with alias words*/
				l++;
				k = 0;
				while (alias_argv[0][k])
				{
					shell[i][l] =
						alias_argv[0]
							  [k]; /*concate each
								  alias worda*/
					k++;
					l++;
				}
				shell[i][l] = '\0'; /*end of each allocation*/
				if (access(shell[i], X_OK) == 0)
				{
					found_alias = 1;
					status = exec_command(shell[i],
							      alias_argv);
					free(shell[i]);
					free(shell);
					free(path_cpy);
					free(dir);
					free(alias_argv_cpy);
					free(alias_argv);
					return (status);
				}
				else
				{
					free(shell[i]);
				}
				i++;
			}
			/*__end__of__execution__*/
			if (!found_alias)
			{
				write(2, argv[0], _strlen(argv[0]));
				write(2, ": ", 2);
				write(2, s, _strlen(s));
				write(2, ": ", 2);
				write(2, argv[0], _strlen(argv[0]));
				write(2, error, _strlen(error));
				free(path_cpy);
				free(dir);
				free(shell);
			}
			return (-1);
		}
		current = current->next;
	}
	/*__END__OF__ALIAS__SHELL__EXECUTION__*/
	i = 0;
	found = 0;
	while (dir[i])
	{
		shell[i] = malloc(sizeof(*shell[i]) *
				  (_strlen(dir[i]) + _strlen(argv[0]) + 2));
		if (shell[i] == NULL)
		{
			free(dir);
			free(path_cpy);
			free(shell);
			return (-1);
		}
		/*manually concates path with slash(/)
		 * and argv */
		l = 0;
		m = 0;
		while (dir[i][m])
		{
			shell[i][l] = dir[i][m];
			l++;
			m++;
		}
		shell[i][l] = '/';
		l++;
		k = 0;
		while (argv[0][k])
		{
			shell[i][l] = argv[0][k];
			l++;
			k++;
		}
		shell[i][l] = '\0';
		/*____end____of___concatenation_____*/
		/* executes file if it's executable */
		if (access(shell[i], X_OK) == 0)
		{
			found = 1;
			status = exec_command(shell[i], argv);
			free(shell[i]);
			free(path_cpy);
			free(dir);
			free(shell);
			return (status);
		}
		else
			free(shell[i]);
		/*___end____of___execution___*/
		i++;
	}
	/*__end__of__command___not___containing___slash___implementation__*/
	/* print error message if file not executable */
	if (!found && access(argv[0], X_OK) == -1)
	{
		write(2, argv[0], _strlen(argv[0]));
		write(2, ": ", 2);
		write(2, s, _strlen(s));
		write(2, ": ", 2);
		write(2, argv[0], _strlen(argv[0]));
		write(2, error, _strlen(error));
		free(path_cpy);
		free(dir);
		free(shell);
		return (127);
	}
	/*_____end___of___error___implementation___*/
	/* execute file if first  command is executable
	 */
	if (!found && access(argv[0], X_OK) == 0)
	{
		status = exec_command(argv[0], argv);
		free(path_cpy);
		free(dir);
		free(shell);
		return (status);
	}
	/*_____end___of___first____command___implementation____*/
	return (0);
}
