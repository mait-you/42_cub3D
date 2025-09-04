/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 12:08:45 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

unsigned int	apply_darkness(t_program *prog, t_color color, int dist)
{
	double factor;

	factor = (double)dist / WIN_HEIGHT / 2;
	if (factor < 0.0)
		factor = 0.0;
	if (factor > 1.0)
		factor = 1.0;
	color.r *= (factor + 0.4);
	color.g *= (factor + 0.4);
	color.b *= (factor + 0.4);
	return (create_rgb(prog, color));
}

int	draw_background(t_program *prog, t_config *config, t_image *img)
{
	int				x;
	int				y;
	int				mid_height;
	unsigned int	color;
	int				dist;

	mid_height = img->height / 2;
	y = 0;
	while (y < img->height)
	{
		x = 0;
		dist = abs(y - mid_height);
		while (x < img->width)
		{
			if (y < mid_height)
				color = apply_darkness(prog, config->ceiling_color, dist);
			else
				color = apply_darkness(prog, config->floor_color, dist);
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
	return (SUCCESS);
}
