/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 19:32:27 by mait-you         ###   ########.fr       */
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

void	draw_border(t_image *img, unsigned int color, int thickness)
{
	int	x;
	int	y;

	y = 0;
	while (y < thickness)
	{
		x = 0;
		while (x < img->width)
		{
			put_pixel(img, x, y, color);
			put_pixel(img, x, img->height - 1 - y, color);
			x++;
		}
		y++;
	}
	x = 0;
	while (x < thickness)
	{
		y = 0;
		while (y < img->height)
		{
			put_pixel(img, x, y, color);
			put_pixel(img, img->width - 1 - x, y, color);
			y++;
		}
		x++;
	}
}

void	clear_image(t_image *img, unsigned int color, t_point start, t_point end)
{
	int x;
	int	y;

	y = start.y;
	while (y < end.y)
	{
		x = start.x;
		while (x < end.x)
		{
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
}
