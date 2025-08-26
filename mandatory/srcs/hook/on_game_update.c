/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_game_update.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:48:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/26 20:19:51 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	handle_player_movement(t_program *prog)
{
	double		new_pos_x;
	double		new_pos_y;

	new_pos_x = prog->player.pos_x;
	new_pos_y = prog->player.pos_y;
	if (prog->keys.w)
	{
		new_pos_x += prog->player.dir_x * WALK_SPEED;
		new_pos_y += prog->player.dir_y * WALK_SPEED;
	}
	else if (prog->keys.s)
	{
		new_pos_x -= prog->player.dir_x * WALK_SPEED;
		new_pos_y -= prog->player.dir_y * WALK_SPEED;
	}
	if (prog->keys.a)
	{
		new_pos_x += prog->player.dir_y * WALK_SPEED;
		new_pos_y -= prog->player.dir_x * WALK_SPEED;
	}
	else if (prog->keys.d)
	{
		new_pos_x -= prog->player.dir_y * WALK_SPEED;
		new_pos_y += prog->player.dir_x * WALK_SPEED;
	}
	if (prog->keys.left)
		camera_rotation(prog, KEY_LEFT);
	else if (prog->keys.right)
		camera_rotation(prog, KEY_RIGHT);
	if (prog->config.map.grid[(int)new_pos_y][(int)new_pos_x] == '0')
	{
		prog->player.pos_x = new_pos_x;
		prog->player.pos_y = new_pos_y;
	}
}

int	on_game_update(t_program *prog)
{
	handle_player_movement(prog);
	render_raycasting(prog);
	return (SUCCESS);
}
