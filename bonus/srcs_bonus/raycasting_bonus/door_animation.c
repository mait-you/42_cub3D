/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:27:02 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/30 17:48:56 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	render_door(t_program *prog)
{
	t_door *door = prog->doors;
	double speed = 2.0;
	prog->delta_time = 1.0 / 60.0;

	double	distance = sqrt(pow(prog->player.pos_x - door->door_pos.x, 2) + pow(prog->player.pos_y - door->door_pos.y, 2));

	if (distance < 2.0)
		door->door_state = true;
	else
		door->door_state = false;

	if (door->door_state && door->door_progress < 1.0)
	{
		door->door_progress += speed * prog->delta_time;
		if (door->door_progress > 1.0)
			door->door_progress = 1.0;
	}
	else if (!door->door_state && door->door_progress > 0.0)
	{
		door->door_progress -= speed * prog->delta_time;
		if (door->door_progress < 0.0)
			door->door_progress = 0.0;
	}
}
