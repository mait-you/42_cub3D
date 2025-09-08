/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 15:16:19 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	put_pixel(t_image *img, int x, int y, unsigned int color)
{
	int	offset;

	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		offset = y * img->size_line + x * (img->bits_per_pixel / 8);
		*(unsigned int *)(img->addr + offset) = color;
	}
}

unsigned int	get_pixel(t_image *img, int x, int y)
{
	int	offset;

	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		offset = y * img->size_line + x * (img->bits_per_pixel / 8);
		return (*(unsigned int *)(img->addr + offset));
	}
	return (0);
}

void	draw_square(t_image *img, t_point pos, unsigned int color, int size)
{
	int	x;
	int	y;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			put_pixel(img, pos.x + x, pos.y + y, color);
			x++;
		}
		y++;
	}
}

unsigned int	create_rgb(t_program *prog, t_color color)
{
	const unsigned char	colors[4] = {color.b, color.g, color.r, color.t};
	const int			c = *(int *)colors;

	return (mlx_get_color_value(prog->mlx_ptr, c));
}

t_color	create_color(unsigned int rgb)
{
	const unsigned char	*bytes = (const unsigned char *)&rgb;
	t_color				color;

	color.b = bytes[0];
	color.g = bytes[1];
	color.r = bytes[2];
	color.t = bytes[3];
	return (color);
}
