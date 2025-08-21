#include "../../includes/cub3d.h"

int	on_game_update(t_program *prog)
{
	(void)prog;
	while (1)
	{
		render_raycasting(prog);
	}
	return (SUCCESS);
}
