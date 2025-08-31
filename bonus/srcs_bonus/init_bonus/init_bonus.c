/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:33:46 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/31 14:13:08 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	load_xpm(t_program *prog, t_texture *texture)
{
	texture->img.img_ptr = mlx_xpm_file_to_image(prog->mlx_ptr, texture->path,
			&texture->img.width, &texture->img.height);
	if (!texture->img.img_ptr)
		return (error_msg("MLX Error", "Failed to load texture", NULL));
	texture->img.addr = mlx_get_data_addr(texture->img.img_ptr,
			&texture->img.bits_per_pixel, &texture->img.size_line,
			&texture->img.endian);
	texture->img.init = true;
	return (SUCCESS);
}

int	init_textures(t_program *prog, t_config *config)
{
	int	i;

	i = 0;
	while (i < DIR_COUNT)
	{
		load_xpm(prog, &config->textures[i]);
		if (config->textures[i].img.init == false)
			return (FAILURE);
		i++;
	}
	load_xpm(prog, &config->door_texture);
	if (config->door_texture.img.init == false)
			return (FAILURE);
	return (SUCCESS);
}

int	init_minimap(t_program *prog, t_minimap *minimap)
{
	minimap->center.x = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	minimap->center.y = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	minimap->radius = MINIMAP_SIZE / 2;
	minimap->wall = 0x00323232;
	minimap->floor = prog->config.floor_color.rgb;
	minimap->space = 0x00000000;
	minimap->player = 0x000F0F0F;
	return (SUCCESS);
}

int init_screen_img(t_program *prog)
{
	t_image *screen_img;

	screen_img = &prog->screen_img;
	screen_img->width = WIN_WIDTH;
	screen_img->height = WIN_HEIGHT;
	screen_img->img_ptr = mlx_new_image(\
		prog->mlx_ptr, screen_img->width, screen_img->height);
	if (!screen_img->img_ptr)
		return (error_msg("MLX Error", "Failed to create new image", NULL));
	screen_img->addr = mlx_get_data_addr(screen_img->img_ptr,
			&screen_img->bits_per_pixel, &screen_img->size_line,
			&screen_img->endian);
	return (SUCCESS);
}

int	init_mlx_staff(t_program *prog)
{
	prog->mlx_ptr = mlx_init();
	if (!prog->mlx_ptr)
		return (error_msg("MLX Error", "Failed to initialize mlx", NULL));
	prog->win_ptr = mlx_new_window(prog->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, TITLE);
	if (!prog->win_ptr)
		return (error_msg("MLX Error", "Failed to initialize win ptr", NULL));
	if (init_textures(prog, &prog->config) == FAILURE)
		return (FAILURE);
	if (init_screen_img(prog) == FAILURE)
		return (FAILURE);
	if (init_minimap(prog, &prog->minimap) != SUCCESS)
		return (error_msg("MLX Error", "Failed to initialize Minimap", NULL));
	return (SUCCESS);
}
