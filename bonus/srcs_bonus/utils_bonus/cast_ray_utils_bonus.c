/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cast_ray_utils_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:11:08 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 10:21:39 by muidbell         ###   ########.fr       */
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
		step_to_next_grid_line(ray);
		if (check_wall_collision(prog, ray))
			break ;
	}
}

/**
 * perpWallDist = (sideDistX - deltaDistX)
 * wall_hit_pos = (vertical) pos_y + perp_wall_dist * raydir_y
*/

void	calculate_wall_hit(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	if (ray->hit_side == VERTICAL)
	{
		ray->perp_wall_dist = ray->sidedist_x - ray->delta_x;
		if (ray->raydir_x > 0)
			ray->wall_dir = WEST;
		else
			ray->wall_dir = EAST;
		ray->wall_hit_pos = prog->player.pos_y + ray->perp_wall_dist
			* ray->raydir_y;
	}
	else
	{
		ray->perp_wall_dist = ray->sidedist_y - ray->delta_y;
		if (ray->raydir_y > 0)
			ray->wall_dir = NORTH;
		else
			ray->wall_dir = SOUTH;
		ray->wall_hit_pos = prog->player.pos_x + ray->perp_wall_dist
			* ray->raydir_x;
	}
	ray->wall_hit_pos = ray->wall_hit_pos - (int)ray->wall_hit_pos;
}

/*
 * wall_height      = WIN_HEIGHT / perp_wall_dist
 * wall_half_height = wall_height / 2
 * screen_center    = WIN_HEIGHT / 2
 * draw_wall_start  = screen_center - wall_half_height
 * draw_wall_end    = screen_center + wall_half_height
*/

void	calculate_wall_height(t_program *prog)
{
	int		wall_half_height;
	int		screen_center;
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->wall_height = (int)(WIN_HEIGHT / ray->perp_wall_dist);
	wall_half_height = ray->wall_height / 2;
	screen_center = WIN_HEIGHT / 2;
	ray->draw_start = screen_center - wall_half_height;
	ray->draw_end = screen_center + wall_half_height;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}

void	render_wall(t_program *prog, int screen_x)
{
	t_ray		*ray;
	t_texture	texture;
	int			door_index;
	bool		should_render;

	ray = &prog->raycasting;
	door_index = 0;
	should_render = false;
	if (ray->hit_door)
	{
		should_render = handle_door_rendering(prog, &texture, &door_index);
		if (!should_render)
			return ;
	}
	else
		texture = choose_wall_texture(prog);
	init_texture_coords(prog, &texture);
	if (should_render)
		correct_door_tex(prog, &texture, ray->hit_door, door_index);
	draw_texture_column(prog, texture, screen_x);
}
