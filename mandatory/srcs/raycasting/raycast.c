/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/23 21:04:40 by muidbell         ###   ########.fr       */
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
			ray->side = 0;
		}
		else
		{
			ray->sidedist_y += ray->delta_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (ray->map_x < 0 || ray->map_x >= prog->config.map.width ||
			ray->map_y < 0 || ray->map_y >= prog->config.map.height ||
			prog->config.map.grid[ray->map_y][ray->map_x] == '1')
		{
			ray->hit = true;
		}
	}
}

void	calculate_wall_distance(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;

	if (ray->side == 0)
	{
		ray->perp_wall_dist = (ray->map_x - prog->player.pos_x +
			(1 - ray->step_x) / 2) / ray->raydir_x;
		if (ray->raydir_x > 0)
			ray->wall_dir = WEST;
		else
			ray->wall_dir = EAST;
	}
	else
	{
		ray->perp_wall_dist = (ray->map_y - prog->player.pos_y +
			(1 - ray->step_y) / 2) / ray->raydir_y;
		if (ray->raydir_y > 0)
			ray->wall_dir = NORTH;
		else
			ray->wall_dir = SOUTH;
	}
}

void	calculate_wall_height(t_program *prog)
{
	t_ray	*ray;

	ray = &prog->raycasting;

	ray->line_height = (int)(WIN_HEIGHT / ray->perp_wall_dist);

	ray->draw_start = -ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;

	ray->draw_end = ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
}

void	draw_wall_line(t_program *prog, int x)
{
	t_ray	*ray;
	int		y;
	int		color;

	ray = &prog->raycasting;

	if (ray->wall_dir == NORTH)
		color = 0xFF0000;
	else if (ray->wall_dir == SOUTH)
		color = 0x00FF00;
	else if (ray->wall_dir == EAST)
		color = 0x0000FF;
	else
		color = 0xFFFF00;

	if (ray->side == 1)
		color = color / 2;

	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		put_pixel(&prog->img_background, x, y, color);
		y++;
	}
}

void cast_ray(t_program *prog, int x)
{
	t_ray *ray = &prog->raycasting;

	ray->camera_x = 2 * x / (double)WIN_WIDTH - 1;

	ray->raydir_x = prog->player.dir_x + prog->player.plane_x * ray->camera_x;
	ray->raydir_y = prog->player.dir_y + prog->player.plane_y * ray->camera_x;

	ray->map_x = (int)prog->player.pos_x;
	ray->map_y = (int)prog->player.pos_y;

	if (ray->raydir_x == 0)
		ray->delta_x = 1e30;
	else
		ray->delta_x = fabs(1.0 / ray->raydir_x);

	if (ray->raydir_y == 0)
		ray->delta_y = 1e30;
	else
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
	calculate_wall_height(prog);

	draw_wall_line(prog, x);
}

void render_raycasting(t_program *prog)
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
