/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_animation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:27:02 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/08 11:03:22 by muidbell         ###   ########.fr       */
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

	speed = DOOR_ANIMATION_SPEED;
	i = 0;
	while (i < prog->number_of_doors)
	{
		distance = sqrt(pow(prog->player.pos_x - prog->doors[i].door_pos.x - PLAYER_POS_OFFSET, 2) +
						pow(prog->player.pos_y - prog->doors[i].door_pos.y - PLAYER_POS_OFFSET, 2));

		prog->doors[i].door_state = (distance < DOOR_OPEN_DISTANCE);

		if (prog->doors[i].door_state && prog->doors[i].door_progress < DOOR_PROGRESS_MAX)
		{
			prog->doors[i].door_progress += speed * prog->delta_time;
			if (prog->doors[i].door_progress > DOOR_PROGRESS_MAX)
				prog->doors[i].door_progress = DOOR_PROGRESS_MAX;
		}
		else if (!prog->doors[i].door_state && prog->doors[i].door_progress > DOOR_PROGRESS_MIN)
		{
			prog->doors[i].door_progress -= speed * prog->delta_time;
			if (prog->doors[i].door_progress < DOOR_PROGRESS_MIN)
				prog->doors[i].door_progress = DOOR_PROGRESS_MIN;
		}
		i++;
	}
}
