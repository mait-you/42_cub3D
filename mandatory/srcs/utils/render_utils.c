/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/11 08:29:55 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

void	clear_minimap(t_minimap *minimap)
{
	int	x;
	int	y;

	y = 0;
	while (y < minimap->minimap_img.height)
	{
		x = 0;
		while (x < minimap->minimap_img.width)
		{
			put_pixel(&minimap->minimap_img, x, y, minimap->space);
			x++;
		}
		y++;
	}
}

void	put_pixel(t_image *img, int x, int y, unsigned int color)
{
	int	offset;

	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
	{
		offset = y * img->size_line + x * (img->bits_per_pixel / 8);
		*(unsigned int *)(img->addr + offset) = color;
	}
}

void	put_block(
	t_image *img, t_point pos, unsigned int color, int block_size)
{
	int		i;
	int		j;

	i = 0;
	while (i < block_size)
	{
		j = 0;
		while (j < block_size)
		{
			put_pixel(img, pos.x + j, pos.y + i, color);
			j++;
		}
		i++;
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
