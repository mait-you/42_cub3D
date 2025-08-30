/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:33:46 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 17:57:19 by mait-you         ###   ########.fr       */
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
	return (SUCCESS);
}

int	init_minimap(t_program *prog, t_minimap *minimap)
{
	minimap->minimap_img.width = MINIMAP_WIDTH;
	minimap->minimap_img.height = MINIMAP_HEIGHT;
	if (!minimap->minimap_img.init)
	{
		minimap->minimap_img.img_ptr = mlx_new_image(prog->mlx_ptr,
			MINIMAP_WIDTH, MINIMAP_HEIGHT);
		if (!minimap->minimap_img.img_ptr)
			return (FAILURE);
		minimap->minimap_img.init = true;
	}
	minimap->minimap_img.addr = mlx_get_data_addr(minimap->minimap_img.img_ptr,
		&minimap->minimap_img.bits_per_pixel, &minimap->minimap_img.size_line,
		&minimap->minimap_img.endian);
	minimap->wall = 0x404040;
	minimap->floor = prog->config.floor_color.rgb;
	minimap->space = 0x00000000;
	minimap->player = 0xFF0000;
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
	if (init_minimap(prog, &prog->minimap) != SUCCESS)
		return (error_msg("MLX Error", "Failed to initialize Minimap", NULL));
	return (SUCCESS);
}
