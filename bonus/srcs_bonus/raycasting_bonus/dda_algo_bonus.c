/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_algo_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:04:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/06 22:24:05 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	find_door_pos(t_program *prog, int x, int y)
{
	int	i;

	i = 0;
	while (i < prog->number_of_doors)
	{
		if (prog->doors[i].door_pos.x == x && prog->doors[i].door_pos.y == y)
			return (i);
		i++;
	}
	return (-1);
}

void	step_to_next_grid_line(t_ray *ray)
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
}

bool	check_wall_collision(t_program *prog, t_ray *ray)
{
	char	current_cell;

	if (ray->map_x < 0 || ray->map_x >= prog->config.map.width ||
		ray->map_y < 0 || ray->map_y >= prog->config.map.height)
	{
		ray->hit = true;
		return (true);
	}

	current_cell = prog->config.map.grid[ray->map_y][ray->map_x];

	if (current_cell == HIT_WALL)
	{
		ray->hit = true;
		return (true);
	}
	else if (current_cell == HIT_DOOR)
		return (handle_door_collision(prog, ray));

	return (false);
}

bool	handle_door_collision(t_program *prog, t_ray *ray)
{
	int		door_index;
	double	door_progress;
	double	hit_position;
	double	shifted_position;

	door_index = find_door_pos(prog, ray->map_x, ray->map_y);
	if (door_index < 0)
		return (false);

	door_progress = ease_in_out(prog->doors[door_index].door_progress);
	if (ray->side == VERTICAL)
		hit_position = prog->player.pos_y + (ray->sidedist_x - ray->delta_x) * ray->raydir_y;
	else
		hit_position = prog->player.pos_x + (ray->sidedist_y - ray->delta_y) * ray->raydir_x;
	hit_position -= floor(hit_position);
	shifted_position = hit_position + door_progress;
	if (shifted_position >= 1.0)
		return (false);
	else
	{
		ray->hit_door = true;
		ray->hit = true;
		return (true);
	}
}

void	perform_dda(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;

	ray->hit = false;
	ray->hit_door = false;

	while (!ray->hit)
	{
		step_to_next_grid_line(ray);
		if (check_wall_collision(prog, ray))
			break;
	}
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
	else
		ray->delta_x = 1e30;
	if (ray->raydir_y != 0)
		ray->delta_y = fabs(1.0 / ray->raydir_y);
	else
		ray->delta_y = 1e30;
	set_steps_sidedist(prog, ray);
}

void	calculate_wall_height(t_program *prog)
{
	int		wall_half_height;
	int		screen_center;
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_wall_dist);
	wall_half_height = ray->line_height / 2;
	screen_center = WIN_HEIGHT / 2;
	ray->draw_start = screen_center - wall_half_height;
	ray->draw_end = screen_center + wall_half_height;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}
