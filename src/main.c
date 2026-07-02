#include "header.h"

static void valid_argc(const int argc)
{
	if (argc != EXPECTED_ARGC)
	{
		if (argc > EXPECTED_ARGC)
			error_exit("pipex:too many arguments to the program.");
		else
			error_exit("pipex:too few arguments to the program.");
	}
}
static void	freeinfo_perr_exit(t_information *i, const char *perr_msg)
{
	free_information(i);
	perror_exit(perr_msg);
}

static void	child_1(t_information *i, int fd_pipe[2], char *const*envp)
{
	int				fd_in;
	close(fd_pipe[0]);
	if (dup2(fd_pipe[1], STDOUT_FILENO) == FUNCTION_FAILED)
	{
		close(fd_pipe[1]);
		perror_exit("dup2");
	}
	close(fd_pipe[1]);
	fd_in = open(i->infile, O_RDONLY);
	if (fd_in == FUNCTION_FAILED)
		perror_exit("open");
	if (dup2(fd_in, STDIN_FILENO) == FUNCTION_FAILED)
	{
		close(fd_in);
		perror_exit("dup2");
	}
	close(fd_in);
	if (execve(i->cmd1.path_and_command, i->cmd1.args, envp) == FUNCTION_FAILED)
		perror_exit("execve");
}

static void	child_2(t_information *i, int fd_pipe[2], char *const* envp)
{
	int				fd_out;

	close(fd_pipe[1]);
	if (dup2(fd_pipe[0], STDIN_FILENO) == FUNCTION_FAILED)
	{
		close(fd_pipe[0]);
		perror_exit("dup2");
	}
	close(fd_pipe[0]);
	fd_out = open(i->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd_out == FUNCTION_FAILED)
       	perror_exit("open");
	if (dup2(fd_out, STDOUT_FILENO) == FUNCTION_FAILED)
	{
		close(fd_out);
		perror_exit("dup2");
	}
	close(fd_out);
	if (execve(i->cmd2.path_and_command, i->cmd2.args, envp) == FUNCTION_FAILED)
		perror_exit("execve");
}

static void	create_processes(t_information *i, t_runtime *r, char *const * envp)
{
	r->id_1 = fork();
	if (r->id_1 == 0)
		child_1(i, r->fd_pipe, envp);
	else if (r->id_1 == FUNCTION_FAILED)
	{
		close(r->fd_pipe[0]);
		close(r->fd_pipe[1]);
		freeinfo_perr_exit(i, "fork");
	}
	r->id_2 = fork();
	if (r->id_2 == 0)
		child_2(i, r->fd_pipe, envp);
	else if (r->id_2 == FUNCTION_FAILED)
	{
		close(r->fd_pipe[0]);
		close(r->fd_pipe[1]);
		waitpid(r->id_1, NULL, 0);
		freeinfo_perr_exit(i, "fork");	
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_information	i;
	t_runtime		r;
	int		ret;

	valid_argc((const int)argc);
	ret = init_information(&i, (const char **)argv, (const char **)envp);
	if (ret == FUNCTION_ALLOCATION_FAILED)
		perror_exit("malloc");
	else if (ret == FUNCTION_FAILED)
		error_exit("pipex:command not found");
	if (pipe(r.fd_pipe) == FUNCTION_FAILED)
		freeinfo_perr_exit(&i, "pipe");
	create_processes(&i, &r, envp);
	close(r.fd_pipe[0]);
	close(r.fd_pipe[1]);
	waitpid(r.id_1, NULL, 0);
	waitpid(r.id_2, NULL, 0);
	free_information(&i);
	return 0;
}
