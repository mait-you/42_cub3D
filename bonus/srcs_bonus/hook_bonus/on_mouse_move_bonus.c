/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_mouse_move_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:57:04 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 17:40:35 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * 2D Rotation Formula
 x′ = x * cos(θ) − y * sin(θ)
 y′ = x * sin(θ) + y * cos(θ)
 */
static void	apply_rotation_formula(double *x, double *y, double dx)
{
	const double	old_x = *x;

	*x = old_x * cos(dx) - *y * sin(dx);
	*y = old_x * sin(dx) + *y * cos(dx);
}

int	on_mouse_move(int x, int y, t_program *prog)
{
	static int		last_x;
	static bool		init = false;
	int				dx;

	(void)y;
	if (init == false)
	{
		last_x = x;
		init = true;
		return (SUCCESS);
	}
	dx = x - last_x;
	last_x = x;
	apply_rotation_formula
		(&prog->player.dir_x, &prog->player.dir_y, dx * MOUSE_SENSITIVITY);
	apply_rotation_formula
		(&prog->player.plane_x, &prog->player.plane_y, dx * MOUSE_SENSITIVITY);
	return (SUCCESS);
}
