/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_algo_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:04:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/31 17:09:17 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	perform_dda(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->hit = false;
	ray->hit_door = false;
	while (!ray->hit)
	{
		if (ray->sidedist_x < ray->sidedist_y)
		{
			ray->sidedist_x += ray->delta_x;
			ray->map_x += ray->step_x;
			ray->side = VERTICAL;
		}
		else
		{
			ray->sidedist_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = HORIZONTAL;
		}
		if (prog->config.map.grid[ray->map_y][ray->map_x] == '1')
			ray->hit = true;
		if (prog->config.map.grid[ray->map_y][ray->map_x] == 'D')
		{
			if (prog->doors->door_progress < 0.99)
				ray->hit_door = true;
			else
				continue;
		}
	}
}

void	set_steps_sidedist(t_program *prog, t_ray *ray)
{
	if (ray->raydir_x < 0)
	{
		ray->step_x = -1;
		ray->sidedist_x = (prog->player.pos_x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = 1;
		ray->sidedist_x = (ray->map_x + 1.0 - prog->player.pos_x)
			* ray->delta_x;
	}
	if (ray->raydir_y < 0)
	{
		ray->step_y = -1;
		ray->sidedist_y = (prog->player.pos_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->sidedist_y = (ray->map_y + 1.0 - prog->player.pos_y)
			* ray->delta_y;
	}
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
	if (ray->raydir_y != 0)
		ray->delta_y = fabs(1.0 / ray->raydir_y);
	set_steps_sidedist(prog, ray);
}

void	calculate_wall_height(t_program *prog)
{
	int		half_height;
	int		screen_center;
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_wall_dist);
	half_height = ray->line_height / 2;
	screen_center = WIN_HEIGHT / 2;
	ray->draw_start = screen_center - half_height;
	ray->draw_end = screen_center + half_height;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}
