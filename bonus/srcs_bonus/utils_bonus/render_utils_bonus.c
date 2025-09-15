/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 22:45:59 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	put_pixel(t_image *img, t_point point, unsigned int color)
{
	int	offset;

	if (point.x >= 0 && point.x < img->width
		&& point.y >= 0 && point.y < img->height)
	{
		offset = point.y * img->size_line + point.x * PIXEL_SIZE;
		*(unsigned int *)(img->addr + offset) = color;
	}
}

unsigned int	get_pixel(t_image *img, t_point point)
{
	int	offset;

	if (point.x >= 0 && point.x < img->width
		&& point.y >= 0 && point.y < img->height)
	{
		offset = point.y * img->size_line + point.x * PIXEL_SIZE;
		return (*(unsigned int *)(img->addr + offset));
	}
	return (0);
}

void	draw_square(t_image *img, t_point pos, unsigned int color, int size)
{
	t_point	pixel;
	int		x;
	int		y;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			pixel.x = pos.x + x;
			pixel.y = pos.y + y;
			put_pixel(img, pixel, color);
			x++;
		}
		y++;
	}
}

unsigned int	create_argb(t_color color)
{
	const unsigned char	colors[4] = {color.b, color.g, color.r, color.a};

	return (*(unsigned int *)colors);
}

t_color	create_color(unsigned int argb)
{
	const unsigned char	*bytes = (const unsigned char *)&argb;
	t_color				color;

	color.b = bytes[0];
	color.g = bytes[1];
	color.r = bytes[2];
	color.a = bytes[3];
	return (color);
}
