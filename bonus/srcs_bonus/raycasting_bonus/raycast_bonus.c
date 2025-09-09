/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 13:21:01 by muidbell         ###   ########.fr       */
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
	int	door_index;

	door_index = 0;
	while (door_index < prog->number_of_doors)
	{
		prog->doors[door_index].door_state = false;
		prog->doors[door_index].door_progress = 0.0;
		door_index++;
	}
}

void	draw_texture_column(t_program *prog, t_texture texture, int screen_x)
{
	t_ray	*ray;
	int		screen_y;

	ray = &prog->raycasting;
	screen_y = texture.y;

	while (screen_y <= ray->draw_end)
	{
		texture.tex_y = (int)texture.tex_pos;
		if (texture.tex_y < 0)
			texture.tex_y = 0;
		if (texture.tex_y >= texture.img.height)
			texture.tex_y = texture.img.height - 1;
		texture.color = get_pixel(&texture.img, texture.tex_x, texture.tex_y);
		put_pixel(&prog->screen_img, screen_x, screen_y, texture.color);

		texture.tex_pos += texture.tex_step;
		screen_y++;
	}
}

void	correct_texture(t_program *prog, t_texture *texture, int is_door, int door_index)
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

t_texture	choose_wall_texture(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;

	if (ray->wall_dir == NORTH)
		return (prog->config.textures[NORTH]);
	else if (ray->wall_dir == SOUTH)
		return (prog->config.textures[SOUTH]);
	else if (ray->wall_dir == EAST)
		return (prog->config.textures[EAST]);
	else
		return (prog->config.textures[WEST]);
}

bool	handle_door_rendering(t_program *prog, t_texture *texture, int *door_index)
{
	t_ray	*ray;
	double	door_progress;

	ray = &prog->raycasting;

	*texture = prog->config.door_texture;

	*door_index = find_door_pos(prog, ray->map_x, ray->map_y);
	if (*door_index < 0)
		return (true);

	door_progress = ease_in_out(prog->doors[*door_index].door_progress);
	ray->wall_x = ray->wall_x + door_progress;

	if (ray->wall_x >= 1.0)
		return (false);

	return (true);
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

	texture->tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2) * texture->tex_step;

	texture->y = ray->draw_start;
}

void	draw_wall_line(t_program *prog, int screen_x)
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
	{
		texture = choose_wall_texture(prog);
	}
	setup_texture_coordinates(prog, &texture);

	if (should_render)
		correct_texture(prog, &texture, ray->hit_door, door_index);
	draw_texture_column(prog, texture, screen_x);
}

void	cast_single_ray(t_program *prog, int screen_column)
{
	init_ray(prog, screen_column);
	perform_dda(prog);
	calculate_wall_distance(prog);
	calculate_wall_height(prog);
	draw_wall_line(prog, screen_column);
}

void	render_raycasting(t_program *prog)
{
	int		screen_column;

	screen_column = 0;
	while (screen_column < WIN_WIDTH)
	{
		cast_single_ray(prog, screen_column);
		screen_column++;
	}
}
