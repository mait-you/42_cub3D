/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:10:44 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/04 15:16:32 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

double	get_curr_time(void)
{
	struct timeval	start;

	gettimeofday(&start, NULL);
	return (start.tv_sec + start.tv_usec / 1000000.0);
}

double	ease_in_out(double t)
{
	if (t < 0.5)
		return (2 * t * t);
	return (1 - 2 * (1 - t) * (1 - t));
}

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
