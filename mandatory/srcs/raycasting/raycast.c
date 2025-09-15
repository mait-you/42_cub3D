/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/15 22:42:56 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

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
	ray->wall_hit_pos -= (int)ray->wall_hit_pos;
}

void	draw_texture_column(t_program *prog, t_texture tex, int x)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	while (tex.screen_y <= ray->draw_end)
	{
		tex.tex_y = (int)tex.tex_row_pos;
		if (tex.tex_y < 0)
			tex.tex_y = 0;
		if (tex.tex_y >= tex.img.height)
			tex.tex_y = tex.img.height - 1;
		tex.color = get_pixel(&tex.img, tex.texture_column, tex.tex_y);
		put_pixel(&prog->screen_img, x, tex.screen_y, tex.color);
		tex.tex_row_pos += tex.tex_row_step;
		tex.screen_y++;
	}
}

void	render_wall(t_program *prog, int x)
{
	t_ray		*ray;
	t_texture	tex;

	ray = &prog->raycasting;
	if (ray->wall_dir == NORTH)
		tex = prog->config.wall_textures[NORTH];
	else if (ray->wall_dir == SOUTH)
		tex = prog->config.wall_textures[SOUTH];
	else if (ray->wall_dir == EAST)
		tex = prog->config.wall_textures[EAST];
	else
		tex = prog->config.wall_textures[WEST];
	tex.texture_column = (int)(ray->wall_hit_pos * (double)tex.img.width);
	if (tex.texture_column < 0)
		tex.texture_column = 0;
	if (tex.texture_column >= tex.img.width)
		tex.texture_column = tex.img.width - 1;
	if (ray->wall_dir == NORTH || ray->wall_dir == EAST)
		tex.texture_column = tex.img.width - tex.texture_column - 1;
	tex.tex_row_step = (double)tex.img.height / ray->wall_height;
	tex.tex_row_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->wall_height / 2)
		* tex.tex_row_step;
	tex.screen_y = ray->draw_start;
	draw_texture_column(prog, tex, x);
}

void	cast_ray(t_program *prog, int x)
{
	init_ray(prog, x);
	perform_dda(prog);
	calculate_wall_hit(prog);
	calculate_wall_height(prog);
	render_wall(prog, x);
}

void	render_raycasting(t_program *prog)
{
	int	x;

	x = 0;
	while (x < WIN_WIDTH)
	{
		cast_ray(prog, x);
		x++;
	}
}
