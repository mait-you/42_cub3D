/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:33:46 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 08:43:06 by mait-you         ###   ########.fr       */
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
	texture->img.load = true;
	return (SUCCESS);
}

int	init_textures(t_program *prog, t_config *config)
{
	int	i;

	i = 0;
	while (i < DIR_COUNT)
	{
		load_xpm(prog, &config->wall_textures[i]);
		if (config->wall_textures[i].img.load == false)
			return (FAILURE);
		i++;
	}
	i = 0;
	while (i < prog->torch_frame)
	{
		load_xpm(prog, &config->torch_texture[i]);
		if (config->torch_texture[i].img.load == false)
			return (FAILURE);
		i++;
	}
	load_xpm(prog, &config->door_texture);
	if (config->door_texture.img.load == false)
		return (FAILURE);
	return (SUCCESS);
}

int	init_screen_img(t_program *prog)
{
	t_image	*screen_img;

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
	prog->config.floor_color.rgbt = create_rgb(\
		prog, prog->config.floor_color);
	prog->config.ceiling_color.rgbt = create_rgb(\
		prog, prog->config.ceiling_color);
	return (SUCCESS);
}

void	init_program(t_program *prog)
{
	ft_memset(prog, 0, sizeof(t_program));
	ft_allocate(0, INIT, prog);
	prog->fd_file_path = -1;
	prog->config.player_pos = (t_point){-1, -1};
	prog->config.player_dir = NO_DIR;
	// prog->config.ceiling_color = (t_color)\
	// 	{NO_COLOR, NO_COLOR, NO_COLOR, BLACK, BLACK};
	// prog->config.floor_color = (t_color)\
	// 	{NO_COLOR, NO_COLOR, NO_COLOR, BLACK, BLACK};
	prog->minimap.center.x = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	prog->minimap.center.y = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	prog->minimap.radius = MINIMAP_SIZE / 2;
}
