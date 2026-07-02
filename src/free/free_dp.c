#include "header.h"
void	free_dp(void **p)
{
	size_t	i;

	if (!p)
		return ;
	i = 0;
	while (p[i]){
		free(p[i]);
		++i;
	}
	free(p);
}
