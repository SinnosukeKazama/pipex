#include "header.h"

int	init_path_and_command(t_information *i)
{
	int ret;
	if (!i)
		return FUNCTION_FAILED;
	ret = search_command_in_paths(i, &i->cmd1);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	ret = search_command_in_paths(i, &i->cmd2);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	return FUNCTION_SUCCEEDED;
}
