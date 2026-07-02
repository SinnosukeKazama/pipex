#include "header.h"

int	init_args(t_information *i, const char **argv)
{
	if (!i || !argv)
		return FUNCTION_FAILED;
	i->cmd1.args = ft_split(argv[2], ' ');
	if (!i->cmd1.args)
		return FUNCTION_ALLOCATION_FAILED;
	i->cmd2.args = ft_split(argv[3], ' ');
	if (!i->cmd2.args)
		return FUNCTION_ALLOCATION_FAILED;
	return FUNCTION_SUCCEEDED;
}
	
