/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_mouse_move_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:57:04 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 10:50:08 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * 2D Rotation Formula or Matrix
 ? x′=x⋅cos(θ)−y⋅sin(θ)
 ? y′=x⋅sin(θ)+y⋅cos(θ)
 */
static void	apply_rotation_formula(double *x, double *y, double angle)
{
	const double	old_x = *x;

	*x = old_x * cos(angle) - *y * sin(angle);
	*y = old_x * sin(angle) + *y * cos(angle);
}

int	on_mouse_move(int x, int y, t_program *prog)
{
	static int		last_x = -1;
	const double	sensitivity = 0.002;
	int				dx;
	double			angle;

	(void)y;
	if (last_x == -1)
		last_x = x;
	dx = x - last_x;
	last_x = x;
	angle = dx * sensitivity;
	apply_rotation_formula
		(&prog->player.dir_x, &prog->player.dir_y, angle);
	apply_rotation_formula
		(&prog->player.plane_x, &prog->player.plane_y, angle);
	return (0);
}
