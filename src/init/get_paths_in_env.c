#include "header.h"

char	*get_paths_in_env(const char **envp){
	size_t	i;

	i = 0;
	while (envp[i]){
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
			return (char *)envp[i] + 5;
		++i;
	}
	return NULL;
}

