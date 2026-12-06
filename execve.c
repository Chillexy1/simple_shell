#include "main.h"
/*
 *Author: Chillexy Steven
 *Program: WinMingle Community C Training
 *Description: creates a child and parent process and executes if executable
 */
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
