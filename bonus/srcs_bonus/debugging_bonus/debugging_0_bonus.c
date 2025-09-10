/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debugging_0_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 12:12:03 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 10:36:22 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	print_debugging_info(t_program *prog)
{
	static int	delaytimer = 0;

	if (delaytimer++ < 5)
		return ;
	printf("\e[2J\e[H");
	texture_debugging_info(prog);
	color_debugging_info(prog);
	player_debugging_info(prog);
	map_debugging_info(prog);
	delaytimer = 0;
}
