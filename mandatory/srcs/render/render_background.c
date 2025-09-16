/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 14:39:12 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	draw_background(t_config *config, t_image *draw_background)
{
	int				x;
	int				y;
	int				mid_height;
	unsigned int	color;

	mid_height = draw_background->height / 2;
	y = 0;
	while (y < draw_background->height)
	{
		x = 0;
		while (x < draw_background->width)
		{
			if (y < mid_height)
				color = config->ceiling_color.rgbt;
			else
				color = config->floor_color.rgbt;
			put_pixel(draw_background, x, y, color);
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
