#include "header.h"

void    free_cmd(t_cmd *c)
{
    if (!c)
        return;
    free(c->command);
    free(c->path_and_command);
    free_dp((void **)c->args);
}