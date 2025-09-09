/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 17:53:13 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 16:02:47 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

bool	handle_door_rendering(t_program *prog, t_texture *texture,
		int *door_index)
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
	int	screen_column;

	screen_column = 0;
	while (screen_column < WIN_WIDTH)
	{
		cast_single_ray(prog, screen_column);
		screen_column++;
	}
}
