#include "header.h"

void	perror_exit(const char *message)
{
	if (message)
		perror(message);
	exit(EXIT_FAILURE);
}
