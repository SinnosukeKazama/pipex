#include "header.h"

void	print_strarray(char **strs){
	size_t	i;

	i = 0;
	while (strs[i]){
		printf("%s\n", strs[i]);
		++i;
	}
}
