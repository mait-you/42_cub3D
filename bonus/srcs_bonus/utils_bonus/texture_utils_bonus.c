/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:02:11 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/12 09:36:40 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	draw_texture_column(t_program *prog, t_texture texture, int screen_x)
{
	t_ray	*ray;
	int		screen_y;
	t_point	point;

	ray = &prog->raycasting;
	screen_y = texture.y;
	while (screen_y <= ray->draw_end)
	{
		texture.tex_y = (int)texture.tex_pos;
		if (texture.tex_y < 0)
			texture.tex_y = 0;
		if (texture.tex_y >= texture.img.height)
			texture.tex_y = texture.img.height - 1;
		point = (t_point){texture.tex_x, texture.tex_y};
		texture.color = get_pixel(&texture.img, point);
		point = (t_point){screen_x, screen_y};
		put_pixel(&prog->screen_img, point, texture.color);
		texture.tex_pos += texture.tex_step;
		screen_y++;
	}
}

void	correct_texture(t_program *prog, t_texture *texture, int is_door,
		int door_index)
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
		return (prog->config.wall_textures[NORTH]);
	else if (ray->wall_dir == SOUTH)
		return (prog->config.wall_textures[SOUTH]);
	else if (ray->wall_dir == EAST)
		return (prog->config.wall_textures[EAST]);
	else
		return (prog->config.wall_textures[WEST]);
}
