#ifndef HEADER_H
#define HEADER_H

#define FUNCTION_ALLOCATION_FAILED -2
#define FUNCTION_FAILED -1
#define FUNCTION_SUCCEEDED 1
#define EXPECTED_ARGC	5

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "../libft/libft.h"

typedef struct	s_cmd{
	char    *command;
	char    *path_and_command;
	char    **args;
}	t_cmd;

typedef struct  s_information{
	char	*infile;
	char	*outfile;
	char	**paths;
	t_cmd	cmd1;
	t_cmd	cmd2;
}   t_information;

typedef struct	s_runtime{
	pid_t			id_1;
	pid_t			id_2;
	int				fd_pipe[2];
}	t_runtime;

int	open_infile		(t_information *i);
int	open_outfile	(t_information *i);
//init
int	init_cmd		(t_information *i, const char **argv);
int     init_information		(t_information *i, const char ** argv, const char **envp);
int	init_paths		(t_information *i, const char **envp);
int	init_command_with_slash		(t_information *i);
int	init_path_and_command	(t_information *i);
int	init_args		(t_information *i, const char **argv);
int	init_file		(t_information *i, const char **argv);

char	*get_paths_in_env	(const char **envp);
int	search_command_in_paths	(t_information *i, t_cmd *c);
//
void	print_strarray		(char **strs);

void	free_dp			(void **p);
void	free_information(t_information *i);
void	free_cmd		(t_cmd *c);

void	error_exit		(const char *message);
void	perror_exit		(const char *message);

#endif
