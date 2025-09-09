/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 11:37:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 16:04:54 by muidbell         ###   ########.fr       */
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
		init(prog, (t_dir_plane){DIR_NORTH_X, DIR_NORTH_Y, \
			PLANE_NORTH_X, PLANE_NORTH_Y});
	else if (dir_vu == SOUTH)
		init(prog, (t_dir_plane){DIR_SOUTH_X, DIR_SOUTH_Y, \
			PLANE_SOUTH_X, PLANE_SOUTH_Y});
	else if (dir_vu == EAST)
		init(prog, (t_dir_plane){DIR_EAST_X, DIR_EAST_Y, \
			PLANE_EAST_X, PLANE_EAST_Y});
	else if (dir_vu == WEST)
		init(prog, (t_dir_plane){DIR_WEST_X, DIR_WEST_Y, \
			PLANE_WEST_X, PLANE_WEST_Y});
	else
		return (error_msg("Error", "", "init_player"));
	prog->prev_time = get_curr_time();
	return (SUCCESS);
}

void	init_ray(t_program *prog, int x)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->camera_x = 2 * x / (double)WIN_WIDTH - 1;
	ray->raydir_x = prog->player.dir_x + prog->player.plane_x * ray->camera_x;
	ray->raydir_y = prog->player.dir_y + prog->player.plane_y * ray->camera_x;
	ray->map_x = (int)prog->player.pos_x;
	ray->map_y = (int)prog->player.pos_y;
	if (ray->raydir_x != 0)
		ray->delta_x = fabs(1.0 / ray->raydir_x);
	else
		ray->delta_x = 1e30;
	if (ray->raydir_y != 0)
		ray->delta_y = fabs(1.0 / ray->raydir_y);
	else
		ray->delta_y = 1e30;
	set_steps_sidedist(prog, ray);
}

void	initialize_doors(t_program *prog)
{
	int	door_index;

	door_index = 0;
	while (door_index < prog->number_of_doors)
	{
		prog->doors[door_index].door_state = false;
		prog->doors[door_index].door_progress = 0.0;
		door_index++;
	}
}
