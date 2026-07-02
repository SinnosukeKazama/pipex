#include "header.h"

int	search_command_in_paths(t_information *i, t_cmd *c)
{
	size_t	index;
	char	*path_command;

	if (!i || !c)
		return FUNCTION_FAILED;
	index = 0;
	while (i->paths[index])
	{
		path_command = ft_strjoin(i->paths[index], c->command);
		if (!path_command)
			return FUNCTION_ALLOCATION_FAILED;
		if (access(path_command, X_OK) == 0)
		{
			c->path_and_command = path_command;
			return FUNCTION_SUCCEEDED;
		}
		free(path_command);
		++index;
	}
	return FUNCTION_FAILED;
}
