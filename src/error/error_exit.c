#include "header.h"

void	error_exit(const char *message)
{
	if (message)
		ft_putendl_fd((char *)message, STDERR_FILENO);
	exit(EXIT_FAILURE);
}
