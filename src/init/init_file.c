#include "header.h"

int	init_file(t_information *i, const char **argv)
{
    if (!i || !argv)
        return FUNCTION_FAILED;
    i->infile = ft_strdup(argv[1]);
    if (!i->infile)
        return FUNCTION_ALLOCATION_FAILED;
    i->outfile = ft_strdup(argv[4]);
    if (!i->outfile)
		return FUNCTION_ALLOCATION_FAILED;
	return FUNCTION_SUCCEEDED;
}