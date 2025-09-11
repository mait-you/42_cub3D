/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_window_close.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:54:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/30 10:53:23 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	on_window_close(t_program *prog)
{
	cleanup_exit(prog, SUCCESS);
	return (SUCCESS);
}
