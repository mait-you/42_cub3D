/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_window_close.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 09:54:29 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/30 09:54:31 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	on_window_close(t_program *prog)
{
	cleanup_exit(prog);
	return (SUCCESS);
}
