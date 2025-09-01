/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 18:10:44 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/31 18:38:29 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

double	get_curr_time(void)
{
	struct timeval	start;
	gettimeofday(&start, NULL);

	return (start.tv_sec + start.tv_usec / 1000000.0);
}

double	ease_in_out(double t)
{
	if (t < 0.5)
		return (2 * t * t);
	return (1 - 2 * (1 - t) * (1 - t));
}
