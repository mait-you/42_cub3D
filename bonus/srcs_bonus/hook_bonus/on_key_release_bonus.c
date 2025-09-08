/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_key_release_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 12:04:35 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 12:04:47 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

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
