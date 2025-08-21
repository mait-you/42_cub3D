/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/21 18:10:08 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"


void cast_ray(t_program *prog, int x)
{
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;

	camera_x = 2 * x / (double)WIN_WIDTH - 1;

	ray_dir_x = prog->player.dir_x + prog->player.plane_x * camera_x;
	ray_dir_y = prog->player.dir_y + prog->player.plane_y * camera_x;

}

void render_raycasting(t_program *prog)
{
	int		x;

	x = 0;
	while (x < WIN_WIDTH  - 1)
	{
		cast_ray(prog, x);
		x++;
	}
}
