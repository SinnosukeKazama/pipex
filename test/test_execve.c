#include <stdio.h>
#include <unistd.h>
#include "header.h"

#define ERROR_ARROCATE -1
#define COULD_NOT_FIND_PATH -2
#define FIND_PATH 1

//dest[32]くらいで容量余裕
int	serch_path(char *dest, const char *command){
	const char	*paths[] = {
		"/user/bin/",
		"/bin/",
		NULL
	};
	size_t	i;
	char	*path_command;

	i = 0;
	while (paths[i]){
		path_command = ft_strjoin(paths[i], command);
		if (!path_command)
			return ERROR_ARROCATE;
		if (access(path_command, X_OK) == 0){
			strcpy(dest, path_command);
			free(path_command);
			return FIND_PATH;
		}
		free(path_command);
		++i;
	}
	return COULD_NOT_FIND_PATH;
}

int main(int ac, char **av){
	
	char	**exargv = {NULL};
	char	*const exenvp[] = {NULL};

	char	*path_command;
	const char	*command = av[1];
	
	path_command = calloc(32, sizeof(char));
	if (!path_command)
		return 1;
	if (serch_path(path_command, command) != FIND_PATH){
		printf("could not find the path.\n");
		return (free(path_command), 1);
	}
	if (execve(path_command, exargv, exenvp) == -1)
	{
		printf("error: %s\n", command);
		perror("");
		return (free(path_command), 1);
	}
	free(path_command);
	
	return 0;
}
