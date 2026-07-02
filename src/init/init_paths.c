#include "header.h"

int	init_paths(t_information *i, const char **envp){
	char	*path;/* points into envp, do not free */

	if (!envp || !(*envp))
		return FUNCTION_FAILED;

	path = get_paths_in_env(envp);
	if (!path)
		return FUNCTION_FAILED;
	i->paths = ft_split(path, ':');
	if (!(i->paths))
		return FUNCTION_ALLOCATION_FAILED;
	return FUNCTION_SUCCEEDED;
}
