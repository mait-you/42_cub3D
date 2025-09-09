/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/09 10:02:59 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	draw_background(t_config *config, t_image *img)
{
	int				x;
	int				y;
	int				mid_height;
	unsigned int	color;

	mid_height = img->height / 2;
	y = 0;
	while (y < img->height)
	{
		x = 0;
		while (x < img->width)
		{
			if (y < mid_height)
				color = config->ceiling_color.rgbt;
			else
				color = config->floor_color.rgbt;
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
