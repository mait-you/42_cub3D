/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_animation_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:27:02 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/11 21:55:05 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	update_door_progress(t_program *prog, int i)
{
	if (prog->doors[i].door_state
		&& prog->doors[i].door_progress < DOOR_PROGRESS_MAX)
	{
		prog->doors[i].door_progress += DOOR_ANIMATION_SPEED * prog->delta_time;
		if (prog->doors[i].door_progress > DOOR_PROGRESS_MAX)
			prog->doors[i].door_progress = DOOR_PROGRESS_MAX;
	}
	else if (!prog->doors[i].door_state
		&& prog->doors[i].door_progress > DOOR_PROGRESS_MIN)
	{
		prog->doors[i].door_progress -= DOOR_ANIMATION_SPEED * prog->delta_time;
		if (prog->doors[i].door_progress < DOOR_PROGRESS_MIN)
			prog->doors[i].door_progress = DOOR_PROGRESS_MIN;
	}
}

void	update_doors(t_program *prog)
{
	int		i;
	double	distance;
	double	curr_time;

	if (!prog->doors || prog->number_of_doors <= 0)
		return ;
	curr_time = get_curr_time();
	prog->delta_time = curr_time - prog->prev_time;
	prog->prev_time = curr_time;
	i = 0;
	while (i < prog->number_of_doors)
	{
		distance = sqrt(pow(prog->player.pos_x - prog->doors[i].door_pos.x
					- PLAYER_POS_OFFSET, 2) + pow(prog->player.pos_y
					- prog->doors[i].door_pos.y - PLAYER_POS_OFFSET, 2));
		prog->doors[i].door_state = (distance < DOOR_OPEN_DISTANCE);
		update_door_progress(prog, i);
		i++;
	}
}
