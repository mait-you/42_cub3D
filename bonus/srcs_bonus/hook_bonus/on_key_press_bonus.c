/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_key_press_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:45:33 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/11 09:59:43 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	on_key_press(int keycode, t_program *prog)
{
	if (keycode == KEY_ESC)
		cleanup_exit(prog, SUCCESS);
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
