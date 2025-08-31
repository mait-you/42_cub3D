/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:27:02 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/31 19:47:43 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	render_door(t_program *prog)
{
	t_door *door = prog->doors;
	double	speed = 2.0;
	double	distance;
	double	curr_time;

	curr_time = get_curr_time();

	prog->delta_time = curr_time - prog->prev_time;
	prog->prev_time = curr_time;
	int  i = 0;
	while (i < prog->number_of_doors)
	{
		distance = sqrt(pow(prog->player.pos_x - door[i].door_pos.x, 2) + pow(prog->player.pos_y - door[i].door_pos.y, 2));

		if (distance < 2.0)
			door[i].door_state = true;
		else
			door[i].door_state = false;

		if (door[i].door_state && door[i].door_progress < 1.0)
		{
			door[i].door_progress += speed * prog->delta_time;
			if (door[i].door_progress > 1.0f)
				door[i].door_progress = 1.0f;
		}
		else if (!door[i].door_state && door[i].door_progress > 0.0f)
		{
			door[i].door_progress -= speed * prog->delta_time;
			if (door[i].door_progress < 0.0f)
				door[i].door_progress = 0.0f;
		}
		i++;
	}
}
