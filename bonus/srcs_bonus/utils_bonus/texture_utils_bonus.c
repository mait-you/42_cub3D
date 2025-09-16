/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:02:11 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 01:56:41 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/**
 * tex_y          = int(tex_row_pos)   // current row in the texture
 * tex_row_pos    += tex_row_step      // step to next row in texture
 * texture_column  = fixed horizontal position in texture
 * color           = get_pixel(texture, texture_column, tex_y)
 * put_pixel(screen, screen_x, screen_y, color)
 *
 * tex_row_step    = texture_height / wall_height
 * tex_row_pos     = (draw_start - WIN_HEIGHT/2 + wall_height/2) * tex_row_step
*/
void	draw_texture_column(t_program *prog, t_texture texture, int screen_x)
{
	t_ray	*ray;
	int		screen_y;
	t_point	point;

	ray = &prog->raycasting;
	screen_y = texture.screen_y;
	while (screen_y <= ray->draw_end)
	{
		texture.tex_y = (int)texture.tex_row_pos;
		if (texture.tex_y < 0)
			texture.tex_y = 0;
		if (texture.tex_y >= texture.img.height)
			texture.tex_y = texture.img.height - 1;
		point = (t_point){texture.texture_column, texture.tex_y};
		texture.color = get_pixel(&texture.img, point);
		point = (t_point){screen_x, screen_y};
		put_pixel(&prog->screen_img, point, texture.color);
		texture.tex_row_pos += texture.tex_row_step;
		screen_y++;
	}
}

bool	door_need_flip(t_program *prog, t_ray *ray, int door_index)
{
	return (((prog->doors[door_index].is_ver_hor == HORIZONTAL)
			&& (ray->wall_dir == NORTH || ray->wall_dir == SOUTH))
		|| ((prog->doors[door_index].is_ver_hor == VERTICAL)
			&& (ray->wall_dir == EAST || ray->wall_dir == WEST)));
}

void	correct_door_tex(t_program *prog, t_texture *tex, int is_door,
		int door_i)
{
	t_ray	*ray;
	bool	flip;

	flip = false;
	ray = &prog->raycasting;
	if (is_door && door_i >= 0)
	{
		if (door_need_flip(prog, ray, door_i))
			flip = true;
	}
	else
	{
		if (ray->wall_dir == WEST || ray->wall_dir == SOUTH)
			flip = true;
	}
	if (flip)
		tex->texture_column = tex->img.width - tex->texture_column - 1;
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
