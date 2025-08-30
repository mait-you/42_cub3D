/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cam_rotation_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:54:42 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/30 10:32:37 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

void	camera_rotation(t_program *prog, int keycode)
{
	double	rotate_speed;
	double	old_dir_x;
	double	old_plane_x;

	rotate_speed = ROTATION_SPEED;
	if (keycode == KEY_LEFT)
		rotate_speed *= -1;
	old_dir_x = prog->player.dir_x;
	old_plane_x = prog->player.plane_x;
	prog->player.dir_x = prog->player.dir_x * cos(rotate_speed)
		- prog->player.dir_y * sin(rotate_speed);
	prog->player.dir_y = old_dir_x * sin(rotate_speed) + prog->player.dir_y
		* cos(rotate_speed);
	prog->player.plane_x = prog->player.plane_x * cos(rotate_speed)
		- prog->player.plane_y * sin(rotate_speed);
	prog->player.plane_y = old_plane_x * sin(rotate_speed)
		+ prog->player.plane_y * cos(rotate_speed);
}
