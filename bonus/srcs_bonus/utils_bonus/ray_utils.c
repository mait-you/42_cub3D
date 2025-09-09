/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:10:44 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 15:27:21 by muidbell         ###   ########.fr       */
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

void	set_steps_sidedist(t_program *prog, t_ray *ray)
{
	if (ray->raydir_x < 0)
	{
		ray->step_x = STEP_LEFT;
		ray->sidedist_x = (prog->player.pos_x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = STEP_RIGHT;
		ray->sidedist_x = (ray->map_x + 1.0 - prog->player.pos_x)
			* ray->delta_x;
	}
	if (ray->raydir_y < 0)
	{
		ray->step_y = STEP_UP;
		ray->sidedist_y = (prog->player.pos_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = STEP_DOWN;
		ray->sidedist_y = (ray->map_y + 1.0 - prog->player.pos_y)
			* ray->delta_y;
	}
}

int	check_corner_collision(t_program *prog, double nx, double ny)
{
	t_collision	collision;

	collision = prog->collision;
	collision.dx = 0.0;
	collision.dy = 0.0;
	collision.cell_x = (int)prog->player.pos_x;
	collision.cell_y = (int)prog->player.pos_y;
	collision.dx = nx - prog->player.pos_x;
	collision.dy = ny - prog->player.pos_y;
	if (collision.dx > 0)
		collision.corner_x = collision.cell_x + 1.0;
	else
		collision.corner_x = collision.cell_x + 0;
	if (collision.dy > 0)
		collision.corner_y = collision.cell_y + 1.0;
	else
		collision.corner_y = collision.cell_y + 0;
	collision.diff_x = nx - collision.corner_x;
	collision.diff_y = ny - collision.corner_y;
	collision.dist = sqrt(collision.diff_x * collision.diff_x + collision.diff_y
			* collision.diff_y);
	return (collision.dist < PLAYER_RADIUS);
}
