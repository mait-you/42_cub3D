/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:37:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/23 17:31:45 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int init_player(t_program *prog)
{
	int	dir_vu;

	dir_vu = prog->config.player_dir;
	prog->player.pos_x = (double)prog->config.player_pos.x + 0.5;
	prog->player.pos_y = (double)prog->config.player_pos.y + 0.5;
	if (dir_vu == NORTH)
	{
		prog->player.dir_x = 0.0;
        prog->player.dir_y = -1.0;
        prog->player.plane_x = 0.66;
        prog->player.plane_y = 0.0;
	}
	else if (dir_vu == SOUTH)
	{
		prog->player.dir_x = 0.0;
        prog->player.dir_y = 1.0;
        prog->player.plane_x = -0.66;
        prog->player.plane_y = 0.0;
	}
	else if (dir_vu == EAST)
	{
		prog->player.dir_x = 1.0;
        prog->player.dir_y = 0.0;
        prog->player.plane_x = 0.0;
        prog->player.plane_y = 0.66;
	}
	else if (dir_vu == WEST)
	{
		prog->player.dir_x = -1.0;
        prog->player.dir_y = 0.0;
        prog->player.plane_x = 0.0;
        prog->player.plane_y = -0.66;
	}
	else
	{
		ft_putendl_fd("Error", 1);
		return (FAILURE);
	}
	// init raycasting
	prog->raycasting.hit = false;
	prog->raycasting.side = 0;
	prog->raycasting.perp_wall_dist = 0;
	prog->raycasting.line_height = 0;
	prog->raycasting.draw_start = 0;
	prog->raycasting.draw_end = 0;
	prog->raycasting.wall_dir = 0;
	return (SUCCESS);
}
