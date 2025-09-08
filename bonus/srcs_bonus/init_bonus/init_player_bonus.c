/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:37:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/08 11:33:34 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	init(t_program *prog, t_dir_plane dir)
{
	prog->player.dir_x = dir.dir_x;
	prog->player.dir_y = dir.dir_y;
	prog->player.plane_x = dir.plane_x;
	prog->player.plane_y = dir.plane_y;
}

int	init_player(t_program *prog)
{
	int	dir_vu;

	dir_vu = prog->config.player_dir;
	prog->player.pos_x = (double)prog->config.player_pos.x + PLAYER_POS_OFFSET;
	prog->player.pos_y = (double)prog->config.player_pos.y + PLAYER_POS_OFFSET;
	if (dir_vu == NORTH)
		init(prog, (t_dir_plane){DIR_NORTH_X, DIR_NORTH_Y, PLANE_NORTH_X, PLANE_NORTH_Y});
	else if (dir_vu == SOUTH)
		init(prog, (t_dir_plane){DIR_SOUTH_X, DIR_SOUTH_Y, PLANE_SOUTH_X, PLANE_SOUTH_Y});
	else if (dir_vu == EAST)
		init(prog, (t_dir_plane){DIR_EAST_X, DIR_EAST_Y, PLANE_EAST_X, PLANE_EAST_Y});
	else if (dir_vu == WEST)
		init(prog, (t_dir_plane){DIR_WEST_X, DIR_WEST_Y, PLANE_WEST_X, PLANE_WEST_Y});
	else
		return (error_msg("Error", "", "init_player"));
	prog->prev_time = get_curr_time();
	return (SUCCESS);
}
