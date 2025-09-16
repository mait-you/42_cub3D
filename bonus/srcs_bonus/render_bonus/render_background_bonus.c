/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/16 09:21:43 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	draw_background(t_config *config, t_image *screen_img)
{
	t_point			current;
	int				mid_height;
	unsigned int	color;

	mid_height = screen_img->height / 2;
	current.y = 0;
	while (current.y < screen_img->height)
	{
		current.x = 0;
		while (current.x < screen_img->width)
		{
			if (current.y < mid_height)
				color = config->ceiling_color.rgbt;
			else
				color = config->floor_color.rgbt;
			put_pixel(screen_img, current, color);
			current.x++;
		}
		current.y++;
	}
	return (SUCCESS);
}
