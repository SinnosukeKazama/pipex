#include "header.h"

int	init_cmd(t_information *i, const char **argv)
{
	int	ret;
	if (!i || !argv)
		return FUNCTION_FAILED;
	ret = init_args(i, argv);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	ret = init_command_with_slash(i);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	ret = init_path_and_command(i);
	if (ret != FUNCTION_SUCCEEDED)
		return ret;
	return FUNCTION_SUCCEEDED;
}
