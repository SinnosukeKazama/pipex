#include "header.h"

int     init_information(t_information *i, const char ** argv, const char **envp)
{
	int	ret;

	ft_bzero(i, sizeof(t_information));
	ret = init_file(i, argv);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	ret = init_paths(i, envp);
	if (ret != FUNCTION_SUCCEEDED)
	{
		free_information(i);
		return ret;
	}
	ret = init_cmd(i, argv);
	if (ret != FUNCTION_SUCCEEDED)
	{
		free_information(i);
		return ret;
	}
	return FUNCTION_SUCCEEDED;
}
