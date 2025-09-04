/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_mouse_move_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:57:04 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 12:07:22 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	camera_rotation_angle(t_program *prog, double angle)
{
	const double	old_dir_x = prog->player.dir_x;
	const double	old_plane_x = prog->player.plane_x;

	prog->player.dir_x = prog->player.dir_x * cos(angle)
		- prog->player.dir_y * sin(angle);
	prog->player.dir_y = old_dir_x * sin(angle)
		+ prog->player.dir_y * cos(angle);
	prog->player.plane_x = prog->player.plane_x * cos(angle)
		- prog->player.plane_y * sin(angle);
	prog->player.plane_y = old_plane_x * sin(angle)
		+ prog->player.plane_y * cos(angle);
}

int	on_mouse_move(int x, int y, t_program *prog)
{
	static int		last_x = -1;
	const double	sensitivity = 0.002;
	double			angle;
	int				dx;

	(void)y;
	if (last_x == -1)
		last_x = x;
	dx = x - last_x;
	last_x = x;
	if (abs(dx) < 2)
		return (0);
	angle = dx * sensitivity;
	camera_rotation_angle(prog, angle);
	return (0);
}
