/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_circle_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/11 18:57:34 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * distance from the center: (x − centerX)^2 + (y − centerY)^2 ≤ radius^2
 */
int	is_point_in_circle(t_point x_y, t_point center_x_y, int radius)
{
	int	dx;
	int	dy;

	dx = x_y.x - center_x_y.x;
	dy = x_y.y - center_x_y.y;
	return ((dx * dx) + (dy * dy) <= (radius * radius));
}

void	draw_circle(\
	t_image *img, t_point center, int radius, unsigned int color)
{
	t_point	current;

	current.y = center.y - radius;
	while (current.y <= center.y + radius)
	{
		current.x = center.x - radius;
		while (current.x <= center.x + radius)
		{
			if (is_point_in_circle(current, center, radius))
				put_pixel(img, current, color);
			current.x++;
		}
		current.y++;
	}
}

void	draw_minimap_circle_border(\
	t_minimap *minimap, int start, int size, unsigned int color)
{
	t_point	current;
	int		outer;
	int		inner;

	outer = start;
	inner = outer - size;
	current.y = minimap->center.y - outer;
	while (current.y <= minimap->center.y + outer)
	{
		current.x = minimap->center.x - outer;
		while (current.x <= minimap->center.x + outer)
		{
			if (is_point_in_circle(current, minimap->center, outer)
				&& !is_point_in_circle(current, minimap->center, inner))
				put_pixel(minimap->ptr_to_screen_img, current, color);
			current.x++;
		}
		current.y++;
	}
}
