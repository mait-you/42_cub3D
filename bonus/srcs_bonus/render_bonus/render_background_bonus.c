/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_background_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:27:32 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 10:53:55 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	fill_background(t_config *config, t_image *img)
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
				color = config->ceiling_color.rgb;
			else
				color = config->floor_color.rgb;
			put_pixel(img, x, y, color);
			x++;
		}
		y++;
	}
}

int	draw_background(t_program *prog, t_config *config, t_image *img)
{
	img->width = WIN_WIDTH;
	img->height = WIN_HEIGHT;
	img->img_ptr = mlx_new_image(prog->mlx_ptr, img->width, img->height);
	if (!img->img_ptr)
		return (error_msg("MLX Error", "Failed to create new image", NULL));
	img->addr = mlx_get_data_addr(img->img_ptr,
			&img->bits_per_pixel, &img->size_line, &img->endian);
	fill_background(config, img);
	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr, img->img_ptr, 0, 0);
	return (SUCCESS);
}
