/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_window_close_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:54:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/11 09:59:02 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	on_window_close(t_program *prog)
{
	cleanup_exit(prog, SUCCESS);
	return (SUCCESS);
}
