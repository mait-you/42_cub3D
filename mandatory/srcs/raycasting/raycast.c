/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/23 20:10:13 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void cast_ray(t_program *prog, int x)
{
	t_ray *ray = &prog->raycasting;

	ray->camera_x = 2 * x / (double)WIN_WIDTH - 1;

	ray->raydir_x = prog->player.dir_x + prog->player.plane_x * ray->camera_x;
	ray->raydir_y = prog->player.dir_y + prog->player.plane_y * ray->camera_x;

	ray->map_x = prog->player.pos_x;
	ray->map_y = prog->player.pos_y;

	ray->delta_x = fabs(1/ray->raydir_x);
	ray->delta_y = fabs(1/ray->raydir_y);

	if (ray->raydir_x < 0)
	{
		ray->sidedist_x = (prog->player.pos_x - ray->map_x) * ray->delta_x;
		ray->step_x = -1;
	}
	else
	{
		ray->sidedist_x = (ray->map_x + 1.0 - prog->player.pos_x) * ray->delta_x;
		ray->step_x = 1;
	}
	if (ray->raydir_y < 0)
	{
		ray->sidedist_y = (prog->player.pos_y - ray->map_y) * ray->delta_y;
		ray->step_y = -1;
	}
	else
	{
		ray->sidedist_y = (ray->map_y + 1.0 - prog->player.pos_y) * ray->delta_y;
		ray->step_y = 1;
	}
}

void render_raycasting(t_program *prog)
{
	int		x;

	draw_background(prog, &prog->config, &prog->img_background);

	x = 0;
	while (x < WIN_WIDTH - 1)
	{
		cast_ray(prog, x);
		x++;
	}
	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr, prog->img_background.img_ptr, 0, 0);
}
