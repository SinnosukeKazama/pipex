#include "header.h"

void	free_information(t_information *i)
{
	free(i->infile);
	free(i->outfile);
	free_dp((void **)i->paths);
	free_cmd(&i->cmd1);
	free_cmd(&i->cmd2);
}