#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

void print_msg(char *msg)
{
	int i = 0;
	
	while (msg[i])
	{
		write(2, &msg[i], 1);
		i++;
	}
}

int ft_cd(char **argv, int i)
{
	if (i != 2)
		return (print_msg("Error: cd: bad arguments\n"), 1);
	if (chdir(argv[1]) < 0)
		return (print_msg("Error: cd: cannot change directory to "), print_msg(argv[1]), print_msg("\n"), 1);
	return 0;
}

void set_pipe(int *fd, int has_pipe, int end)
{
	if (has_pipe && (dup2(fd[end], end) == -1 || close(fd[0]) == -1 || close(fd[1]) == -1))
		print_msg("Error: fatal\n"), exit(1);
}

int	exec(char **argv, char **envp, int i)
{
	int has_pipe, status, fd[2], pid;

	has_pipe = argv[i] && !strcmp(argv[i], "|");
	if (!has_pipe && !strcmp(*argv, "cd"))
		return ft_cd(argv, i);
	if (has_pipe && pipe(fd) == -1)
		print_msg("Error: fatal\n"), exit(1);
	if ((pid = fork()) == -1)
		print_msg("Error: fatal\n"), exit(1);
	if (!pid)
	{
		argv[i] = 0;
		set_pipe(fd, has_pipe, 1);
		execve(*argv, argv, envp);
		print_msg("Error: cannot execute "), print_msg(*argv), print_msg("\n"), exit(1);
	}
	waitpid(pid, &status, 0);
	set_pipe(fd, has_pipe, 0);
	return (WIFEXITED(status) && WEXITSTATUS(status));
}

int main(int argc, char **argv, char **envp)
{
	int i = 0, status = 0;
	(void)argc;

	while (argv[i])
	{
		argv += i + 1;
		i = 0;
		while (argv[i] && strcmp(argv[i], "|") && strcmp(argv[i], ";"))
			i++;
		if (i)
			status = exec(argv, envp, i);
	}
	return (status);
}
