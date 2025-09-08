/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:37:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/04 12:02:52 by mait-you         ###   ########.fr       */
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
	prog->player.pos_x = (double)prog->config.player_pos.x + 0.5 + 1e-6;
	prog->player.pos_y = (double)prog->config.player_pos.y + 0.5 + 1e-6;
	if (dir_vu == NORTH)
		init(prog, (t_dir_plane){0.0, -1.0, 0.66, 0.0});
	else if (dir_vu == SOUTH)
		init(prog, (t_dir_plane){0.0, 1.0, -0.66, 0.0});
	else if (dir_vu == EAST)
		init(prog, (t_dir_plane){1.0, 0.0, 0.0, 0.66});
	else if (dir_vu == WEST)
		init(prog, (t_dir_plane){-1.0, 0.0, 0.0, -0.66});
	else
		return (error_msg("Error", "", "init_player"));
	prog->prev_time = get_curr_time();
	return (SUCCESS);
}
