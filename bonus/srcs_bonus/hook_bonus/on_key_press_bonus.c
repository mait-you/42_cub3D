/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_key_press_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:45:33 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/30 10:53:16 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	on_key_press(int keycode, t_program *prog)
{
	if (keycode == KEY_ESC)
		cleanup_exit(prog);
	if (keycode == KEY_LEFT)
		prog->keys.left = true;
	if (keycode == KEY_RIGHT)
		prog->keys.right = true;
	if (keycode == KEY_W)
		prog->keys.w = true;
	if (keycode == KEY_S)
		prog->keys.s = true;
	if (keycode == KEY_A)
		prog->keys.a = true;
	if (keycode == KEY_D)
		prog->keys.d = true;
	return (SUCCESS);
}

int	on_key_release(int keycode, t_program *prog)
{
	if (keycode == KEY_W)
		prog->keys.w = false;
	if (keycode == KEY_S)
		prog->keys.s = false;
	if (keycode == KEY_A)
		prog->keys.a = false;
	if (keycode == KEY_D)
		prog->keys.d = false;
	if (keycode == KEY_LEFT)
		prog->keys.left = false;
	if (keycode == KEY_RIGHT)
		prog->keys.right = false;
	return (SUCCESS);
}
