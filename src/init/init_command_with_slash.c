#include "header.h"

int	init_command_with_slash(t_information *i)
{
	size_t	arg1_len;
	size_t	command1_size;
	size_t	arg2_len;
	size_t	command2_size;
	
	if (!i)
		return FUNCTION_FAILED;
	if (!(i->cmd1.args) || !(i->cmd1.args[0]))
		return FUNCTION_FAILED;
	if (!(i->cmd2.args) || !(i->cmd2.args[0]))
		return FUNCTION_FAILED;
	arg1_len = ft_strlen(i->cmd1.args[0]);
	command1_size = arg1_len + 2;
	arg2_len = ft_strlen(i->cmd2.args[0]);
	command2_size = arg2_len + 2;
	i->cmd1.command = ft_calloc(command1_size, sizeof(char));
	if (!i->cmd1.command)
		return FUNCTION_ALLOCATION_FAILED;
	i->cmd2.command = ft_calloc(command2_size, sizeof(char));
	if (!i->cmd2.command)
		return FUNCTION_ALLOCATION_FAILED;
	ft_memcpy(i->cmd1.command, "/", 1);
	ft_memcpy(i->cmd1.command + 1, i->cmd1.args[0], arg1_len);
	ft_memcpy(i->cmd2.command, "/", 1);
	ft_memcpy(i->cmd2.command + 1, i->cmd2.args[0], arg2_len);
	return FUNCTION_SUCCEEDED;
}	
