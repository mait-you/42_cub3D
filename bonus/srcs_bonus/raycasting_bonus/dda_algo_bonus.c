/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_algo_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:04:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 16:02:53 by muidbell         ###   ########.fr       */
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

	if (ray->map_x < 0 || ray->map_x >= prog->config.map.width || ray->map_y < 0
		|| ray->map_y >= prog->config.map.height)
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
		hit_position = prog->player.pos_y + (ray->sidedist_x - ray->delta_x)
			* ray->raydir_y;
	else
		hit_position = prog->player.pos_x + (ray->sidedist_y - ray->delta_y)
			* ray->raydir_x;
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

void	setup_texture_coordinates(t_program *prog, t_texture *texture)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	texture->tex_x = (int)(ray->wall_x * (double)texture->img.width);
	if (!ray->hit_door && (ray->wall_dir == NORTH || ray->wall_dir == EAST))
		texture->tex_x = texture->img.width - texture->tex_x - 1;
	if (texture->tex_x < 0)
		texture->tex_x = 0;
	if (texture->tex_x >= texture->img.width)
		texture->tex_x = texture->img.width - 1;
	texture->tex_step = (double)texture->img.height / ray->line_height;
	texture->tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2)
		* texture->tex_step;
	texture->y = ray->draw_start;
}
