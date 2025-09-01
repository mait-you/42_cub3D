/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 16:07:36 by mait-you         ###   ########.fr       */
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

/*
 * distance from the center: (x − centerX)^2 + (y − centerY)^2 ≤ radius^2
 */
int	is_point_in_circle(t_point x_y, t_point center_x_y, int radius)
{
	int dx;
	int dy;

	dx = x_y.x - center_x_y.x;
	dy = x_y.y - center_x_y.y;
	return ((dx * dx) + (dy * dy) <= (radius * radius));
}

void	draw_circle(t_image *img, t_point center, int radius, unsigned int color)
{
	int	x;
	int	y;

	y = center.y - radius;
	while (y <= center.y + radius)
	{
		x = center.x - radius;
		while (x <= center.x + radius)
		{
			if (is_point_in_circle((t_point){x, y}, center, radius))
				put_pixel(img, x, y, color);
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

void	draw_circle_border(\
	t_image *img, t_minimap *minimap, int size, unsigned int color)
{
	t_point	center;
	int		outer;
	int		inner;
	int		x;
	int		y;

	center = minimap->center;
	outer = minimap->radius;
	inner = outer - size;
	y = center.y - outer;
	while (y <= center.y + outer)
	{
		x = center.x - outer;
		while (x <= center.x + outer)
		{
			if (is_point_in_circle((t_point){x, y}, center, outer) &&
				!is_point_in_circle((t_point){x, y}, center, inner))
					put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
}

void draw_circle_gradient(t_program *prog, t_image *img, t_minimap *minimap)
{
	t_color color;
	int i;

	i = 0;
	while (i < BORDER_SIZE)
	{
		color.r = 0x09 + ((0xFF - 0x09) * i) / (BORDER_SIZE - 1);
		color.g = 0x09 + ((0xFF - 0x09) * i) / (BORDER_SIZE - 1);
		color.b = 0x09 + ((0xFF - 0x09) * i) / (BORDER_SIZE - 1);
		draw_circle_border(img, minimap, BORDER_SIZE - i,
			create_rgb(prog, color));
		i++;
	}
}
