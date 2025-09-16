/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_utils_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:10:44 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 10:19:34 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

double	get_curr_time(void)
{
	struct timeval	start;

	gettimeofday(&start, NULL);
	return (start.tv_sec + start.tv_usec / 1000000.0);
}

/**
 *  return = 2 * progress²              // accelerating
 *  return = 1 - 2 * (1 - progress)²    // decelerating
 */

double	acce_then_dece(double progress)
{
	if (progress < 0.5)
		return (2.0 * progress * progress);
	return (1.0 - 2.0 * (1.0 - progress) * (1.0 - progress));
}

/**
 * new_x = old_x * cos(angle) - old_y * sin(angle)
 * new_y = old_x * sin(angle) + old_y * cos(angle)
*/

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

/**
 * sideDistX = (posX - mapX) * deltaDistX
*/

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

/**
 * direction = new_x - current_x
 * dist_to_corner = new_x - corner_x
 * distance = sqrt(dist_to_corner_x² + dist_to_corner_y²)
*/

int	check_corner_collision(t_program *prog, double new_x, double new_y)
{
	t_collision	coll;

	coll.current_x = prog->player.pos_x;
	coll.current_y = prog->player.pos_y;
	coll.cell_x = (int)coll.current_x;
	coll.cell_y = (int)coll.current_y;
	coll.move_dir_x = new_x - coll.current_x;
	coll.move_dir_y = new_y - coll.current_y;
	coll.corner_x = coll.cell_x;
	coll.corner_y = coll.cell_y;
	if (coll.move_dir_x > 0)
		coll.corner_x = coll.cell_x + 1.0;
	if (coll.move_dir_y > 0)
		coll.corner_y = coll.cell_y + 1.0;
	coll.dist_to_corner_x = new_x - coll.corner_x;
	coll.dist_to_corner_y = new_y - coll.corner_y;
	coll.distance = sqrt(coll.dist_to_corner_x * coll.dist_to_corner_x
			+ coll.dist_to_corner_y * coll.dist_to_corner_y);
	return (coll.distance < PLAYER_RADIUS);
}
