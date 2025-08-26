/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_cam_moves.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:54:42 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/26 17:00:17 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void camera_rotation(t_program *prog,  int keycode)
{
	double	rotate_speed;

	rotate_speed = ROTATION_SPEED;
	if (keycode == KEY_LEFT)
		rotate_speed *= -1;

	double old_dir_x = prog->player.dir_x;
	double old_plane_x = prog->player.plane_x;

	prog->player.dir_x = prog->player.dir_x * cos(rotate_speed) -prog->player.dir_y * sin(rotate_speed);
	prog->player.dir_y = old_dir_x * sin(rotate_speed) + prog->player.dir_y * cos(rotate_speed);

	prog->player.plane_x = prog->player.plane_x * cos(rotate_speed) -prog->player.plane_y * sin(rotate_speed);
	prog->player.plane_y = old_plane_x * sin(rotate_speed) + prog->player.plane_y * cos(rotate_speed);
}

void move_player(t_program *prog, int keycode)
{
	double	new_pos_x = prog->player.pos_x;
	double	new_pos_y = prog->player.pos_y;

	if (keycode == KEY_W)
	{
		new_pos_x += prog->player.dir_x * WALK_SPEED;
		new_pos_y += prog->player.dir_y * WALK_SPEED;
	}
	else if (keycode == KEY_S)
	{
		new_pos_x -= prog->player.dir_x * WALK_SPEED;
		new_pos_y -= prog->player.dir_y * WALK_SPEED;
	}
	else if (keycode == KEY_A)
	{
		new_pos_x += prog->player.dir_y * WALK_SPEED;
		new_pos_y -= prog->player.dir_x * WALK_SPEED;
	}
	else if (keycode == KEY_D)
	{
		new_pos_x -= prog->player.dir_y * WALK_SPEED;
		new_pos_y += prog->player.dir_x * WALK_SPEED;
	}
	if (prog->config.map.grid[(int)new_pos_y][(int)new_pos_x] == '0')
	{
		prog->player.pos_x = new_pos_x;
		prog->player.pos_y = new_pos_y;
	}
}
