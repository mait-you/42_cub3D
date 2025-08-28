/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/28 17:44:54 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	perform_dda(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;
	ray->hit = false;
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
			ray->side = HORIZONTEL;
		}
		if (prog->config.map.grid[ray->map_y][ray->map_x] == '1')
			ray->hit = true;
	}
}

void	calculate_wall_distance(t_program *prog)
{
	t_ray *ray = &prog->raycasting;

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

void	calculate_wall_height(t_ray *ray)
{
	int		half_height;
	int		screen_center;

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

void	draw_wall_line(t_program *prog, int x)
{
	t_ray			*ray;
	t_texture		texture;

	ray = &prog->raycasting;

	if (ray->wall_dir == NORTH)
		texture = prog->config.textures[NORTH];
	else if (ray->wall_dir == SOUTH)
		texture = prog->config.textures[SOUTH];
	else if (ray->wall_dir == EAST)
		texture = prog->config.textures[EAST];
	else
		texture = prog->config.textures[WEST];

	texture.tex_x = (int)(ray->wall_x * (double)texture.img.width);
	if (texture.tex_x < 0)
		texture.tex_x = 0;
	if (texture.tex_x >= texture.img.width)
		texture.tex_x = texture.img.width - 1;
	if (ray->wall_dir == EAST || ray->wall_dir == SOUTH)
		texture.tex_x = texture.img.width  - texture.tex_x - 1;

	texture.tex_step = (double)texture.img.height / ray->line_height;
	texture.tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2) * texture.tex_step;

	texture.y = ray->draw_start;
	while (texture.y <= ray->draw_end)
	{
		texture.tex_y = (int)texture.tex_pos;
		if (texture.tex_y < 0)
			texture.tex_y = 0;
		if (texture.tex_y >= texture.img.height)
			texture.tex_y = texture.img.height - 1;

		texture.offset = texture.tex_y * texture.img.size_line + texture.tex_x * (texture.img.bits_per_pixel / 8);
		texture.color = *(unsigned int *)(texture.img.addr + texture.offset);
		if (ray->side == 1)
            texture.color = (texture.color >> 1) & 0x7F7F7F;
		put_pixel(&prog->img_background, x, texture.y, texture.color);
		texture.tex_pos += texture.tex_step;
        texture.y++;
	}
}

void cast_ray(t_program *prog, int x)
{
	t_ray *ray;

	ray	= &prog->raycasting;

	ray->camera_x = 2 * x / (double)WIN_WIDTH - 1;
	ray->raydir_x = prog->player.dir_x + prog->player.plane_x * ray->camera_x;
	ray->raydir_y = prog->player.dir_y + prog->player.plane_y * ray->camera_x;

	ray->map_x = (int)prog->player.pos_x;
	ray->map_y = (int)prog->player.pos_y;

	if (ray->raydir_x != 0)
		ray->delta_x = fabs(1.0 / ray->raydir_x);

	if (ray->raydir_y != 0)
		ray->delta_y = fabs(1.0 / ray->raydir_y);

	if (ray->raydir_x < 0)
	{
		ray->step_x = -1;
		ray->sidedist_x = (prog->player.pos_x - ray->map_x) * ray->delta_x;
	}
	else
	{
		ray->step_x = 1;
		ray->sidedist_x = (ray->map_x + 1.0 - prog->player.pos_x) * ray->delta_x;
	}

	if (ray->raydir_y < 0)
	{
		ray->step_y = -1;
		ray->sidedist_y = (prog->player.pos_y - ray->map_y) * ray->delta_y;
	}
	else
	{
		ray->step_y = 1;
		ray->sidedist_y = (ray->map_y + 1.0 - prog->player.pos_y) * ray->delta_y;
	}

	perform_dda(prog);
	calculate_wall_distance(prog);
	calculate_wall_height(ray);
	draw_wall_line(prog, x);
}

void	render_raycasting(t_program *prog)
{
	int		x;

	if (prog->img_background.img_ptr)
	{
		mlx_destroy_image(prog->mlx_ptr, prog->img_background.img_ptr);
		prog->img_background.img_ptr = NULL;
	}

	draw_background(prog, &prog->config, &prog->img_background);

	x = 0;
	while (x < WIN_WIDTH)
	{
		cast_ray(prog, x);
		x++;
	}

	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr,
		prog->img_background.img_ptr, 0, 0);
}
