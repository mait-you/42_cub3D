/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_mouse_move_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:57:04 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 13:40:56 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

# ifdef __linux__
int on_mouse_enter(t_program *prog)
{
	mlx_mouse_hide(prog->mlx, prog->win);
	return (0);
}

int on_mouse_leave(t_program *prog)
{
	mlx_mouse_show(prog->mlx, prog->win);
	return (0);
}
#endif

void camera_rotation_angle(t_program *prog, double angle)
{
	const double old_dir_x = prog->player.dir_x;
	const double old_plane_x = prog->player.plane_x;

	prog->player.dir_x = prog->player.dir_x * cos(angle)
		- prog->player.dir_y * sin(angle);
	prog->player.dir_y = old_dir_x * sin(angle)
		+ prog->player.dir_y * cos(angle);
	prog->player.plane_x = prog->player.plane_x * cos(angle)
		- prog->player.plane_y * sin(angle);
	prog->player.plane_y = old_plane_x * sin(angle)
		+ prog->player.plane_y * cos(angle);
}

int on_mouse_move(int x, int y, t_program *prog)
{
	double	angle;
	int		dx;

	(void)y;
#ifdef __linux__
	const int		center_x = WIN_WIDTH / 2;
	const double	sensitivity = 0.002;
#else
	static int		last_x = -1;
	const double	sensitivity = 0.002;

#endif
#ifdef __linux__
	dx = x - center_x;
	if (abs(dx) < 2)
		return 0;
	angle = dx * sensitivity;
	camera_rotation_angle(prog, angle);
	mlx_mouse_move(prog->mlx_ptr, prog->win_ptr, center_x, WIN_HEIGHT / 2);
#else
	if (last_x == -1)
		last_x = x;
	dx = x - last_x;
	last_x = x;
	if (abs(dx) < 2)
		return 0;
	angle = dx * sensitivity;
	camera_rotation_angle(prog, angle);
#endif
	return 0;
}
