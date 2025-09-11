/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/11 13:36:18 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	draw_background(t_config *config, t_image *img)
{
	t_point			current;
	int				mid_height;
	unsigned int	color;

	mid_height = img->height / 2;
	current.y = 0;
	while (current.y < img->height)
	{
		current.x = 0;
		while (current.x < img->width)
		{
			if (current.y < mid_height)
				color = config->ceiling_color.rgbt;
			else
				color = config->floor_color.rgbt;
			put_pixel(img, current, color);
			current.x++;
		}
		current.y++;
	}
	return (SUCCESS);
}
