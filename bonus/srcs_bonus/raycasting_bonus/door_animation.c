/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:27:02 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/01 01:34:22 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	render_door(t_program *prog)
{
	int		i;
	double	distance;
	double	speed;

	if (!prog->doors || prog->number_of_doors <= 0)
		return;

	double curr_time = get_curr_time();
	prog->delta_time = curr_time - prog->prev_time;
	prog->prev_time = curr_time;

	speed = 2.5;
	i = 0;
	while (i < prog->number_of_doors)
	{
		distance = sqrt(pow(prog->player.pos_x - prog->doors[i].door_pos.x - 0.5, 2) +
						pow(prog->player.pos_y - prog->doors[i].door_pos.y - 0.5, 2));

		prog->doors[i].door_state = (distance < 2.0);

		if (prog->doors[i].door_state && prog->doors[i].door_progress < 1.0)
		{
			prog->doors[i].door_progress += speed * prog->delta_time;
			if (prog->doors[i].door_progress > 1.0)
				prog->doors[i].door_progress = 1.0;
		}
		else if (!prog->doors[i].door_state && prog->doors[i].door_progress > 0.0)
		{
			prog->doors[i].door_progress -= speed * prog->delta_time;
			if (prog->doors[i].door_progress < 0.0)
				prog->doors[i].door_progress = 0.0;
		}
		i++;
	}
}
