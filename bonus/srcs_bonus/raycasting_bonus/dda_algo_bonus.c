/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_algo_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:04:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 01:52:04 by muidbell         ###   ########.fr       */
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
		ray->hit_side = VERTICAL;
	}
	else
	{
		ray->sidedist_y += ray->delta_y;
		ray->map_y += ray->step_y;
		ray->hit_side = HORIZONTAL;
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
	if (current_cell == HIT_DOOR)
		return (ray_hits_door(prog, ray));
	return (false);
}

/**
 * door_index             = find door at (map_x, map_y)
 * curr_door_open_amount  = accelerate_then_decelerate(door_progress)
 * wall_hit_position      = player_pos + (sidedist - delta) * raydir
 * wall_hit_position     -= int(wall_hit_position)
 * solid_door_position    = wall_hit_position + curr_door_open_amount
 * hit_door               = (solid_door_position < 1.0)
 */

bool	ray_hits_door(t_program *prog, t_ray *ray)
{
	int		door_index;
	double	curr_door_open;
	double	wall_hit_position;
	double	solid_door_position;

	door_index = find_door_pos(prog, ray->map_x, ray->map_y);
	if (door_index < 0)
		return (false);
	curr_door_open = acce_then_dece(prog->doors[door_index].door_progress);
	if (ray->hit_side == VERTICAL)
		wall_hit_position = prog->player.pos_y
			+ (ray->sidedist_x - ray->delta_x) * ray->raydir_y;
	else
		wall_hit_position = prog->player.pos_x
			+ (ray->sidedist_y - ray->delta_y) * ray->raydir_x;
	wall_hit_position -= (int)wall_hit_position;
	solid_door_position = wall_hit_position + curr_door_open;
	if (solid_door_position >= 1.0)
		return (false);
	else
	{
		ray->hit_door = true;
		ray->hit = true;
		return (true);
	}
}

/**
 * texture_column   = wall_hit_pos * texture_width
 * texture_column   = texture_width - texture_column - 1
 * tex_row_step = texture_height / wall_height
 * tex_row_pos  = (draw_start - WIN_HEIGHT/2 + wall_height/2) * tex_row_step
*/

void	init_texture_coords(t_program *prog, t_texture *tex)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	tex->texture_column = (int)(ray->wall_hit_pos * (double)tex->img.width);
	if (!ray->hit_door && (ray->wall_dir == NORTH || ray->wall_dir == EAST))
		tex->texture_column = tex->img.width - tex->texture_column - 1;
	if (tex->texture_column < 0)
		tex->texture_column = 0;
	if (tex->texture_column >= tex->img.width)
		tex->texture_column = tex->img.width - 1;
	tex->tex_row_step = (double)tex->img.height / ray->wall_height;
	tex->tex_row_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->wall_height / 2)
		* tex->tex_row_step;
	tex->screen_y = ray->draw_start;
}
