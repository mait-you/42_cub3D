/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/01 10:44:34 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	calculate_wall_distance(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	if (ray->side == VERTICAL)
	{
		ray->perp_wall_dist = ray->sidedist_x - ray->delta_x;
		if (ray->raydir_x > 0)
			ray->wall_dir = WEST;
		else
			ray->wall_dir = EAST;
		ray->wall_x = prog->player.pos_y + ray->perp_wall_dist * ray->raydir_y;
	}
	else
	{
		ray->perp_wall_dist = ray->sidedist_y - ray->delta_y;
		if (ray->raydir_y > 0)
			ray->wall_dir = NORTH;
		else
			ray->wall_dir = SOUTH;
		ray->wall_x = prog->player.pos_x + ray->perp_wall_dist * ray->raydir_x;
	}
	ray->wall_x -= floor(ray->wall_x);
}

void	initialize_doors(t_program *prog)
{
	int	i;

	i = 0;
	while (i < prog->number_of_doors)
	{
		prog->doors[i].door_state = false;
		prog->doors[i].door_progress = 0.0;
		i++;
	}
}

void	draw_y(t_program *prog, t_texture texture, int x)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	while (texture.y <= ray->draw_end)
	{
		texture.tex_y = (int)texture.tex_pos;
		if (texture.tex_y < 0)
			texture.tex_y = 0;
		if (texture.tex_y >= texture.img.height)
			texture.tex_y = texture.img.height - 1;
		texture.offset = texture.tex_y * texture.img.size_line + texture.tex_x
			* (texture.img.bits_per_pixel / 8);
		texture.color = *(unsigned int *)(texture.img.addr + texture.offset);
		put_pixel(&prog->screen_img, x, texture.y, texture.color);
		texture.tex_pos += texture.tex_step;
		texture.y++;
	}
}

void	apply_texture_rotation(t_program *prog, t_texture *texture, int is_door, int door_index)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	if (is_door && door_index >= 0)
	{
		if (prog->doors[door_index].is_ver_hor == HORIZONTAL)
		{
			if (ray->wall_dir == NORTH || ray->wall_dir == SOUTH)
				texture->tex_x = texture->img.width - texture->tex_x - 1;
		}
		else
		{
			if (ray->wall_dir == EAST || ray->wall_dir == WEST)
				texture->tex_x = texture->img.width - texture->tex_x - 1;
		}
	}
	else
	{
		if (ray->wall_dir == WEST || ray->wall_dir == SOUTH)
			texture->tex_x = texture->img.width - texture->tex_x - 1;
	}
}

void	draw_wall_line(t_program *prog, int x)
{
	t_ray		*ray;
	t_texture	texture;
	int			door_index;

	ray = &prog->raycasting;
	door_index = 0;
	if (ray->hit_door)
	{
		texture = prog->config.door_texture;
		door_index = find_door_pos(prog, ray->map_x, ray->map_y);

		if (door_index >= 0)
		{
			double door_progress = ease_in_out(prog->doors[door_index].door_progress);
			ray->wall_x = ray->wall_x + door_progress;

			if (ray->wall_x >= 1.0)
				return;
		}
	}
	else
	{
		if (ray->wall_dir == NORTH)
			texture = prog->config.textures[NORTH];
		else if (ray->wall_dir == SOUTH)
			texture = prog->config.textures[SOUTH];
		else if (ray->wall_dir == EAST)
			texture = prog->config.textures[EAST];
		else
			texture = prog->config.textures[WEST];
	}

	texture.tex_x = (int)(ray->wall_x * (double)texture.img.width);
	if (texture.tex_x < 0)
		texture.tex_x = 0;
	if (texture.tex_x >= texture.img.width)
		texture.tex_x = texture.img.width - 1;

	apply_texture_rotation(prog, &texture, ray->hit_door, door_index);

	texture.tex_step = (double)texture.img.height / ray->line_height;
	texture.tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2) * texture.tex_step;
	texture.y = ray->draw_start;
	draw_y(prog, texture, x);
}

void	cast_ray(t_program *prog, int x)
{
	init_ray(prog, x);
	perform_dda(prog);
	calculate_wall_distance(prog);
	calculate_wall_height(prog);
	draw_wall_line(prog, x);
}

void	render_raycasting(t_program *prog)
{
	int		x;

	render_door(prog);
	x = 0;
	while (x < WIN_WIDTH)
	{
		cast_ray(prog, x);
		x++;
	}
}
