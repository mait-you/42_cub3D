/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 09:33:46 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/16 10:43:12 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	init_screen_img(t_program *prog)
{
	t_image *const	screen_img = &prog->screen_img;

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

static int	load_texture(t_program *prog, t_texture *texture)
{
	texture->img.img_ptr = mlx_xpm_file_to_image(prog->mlx_ptr, \
		texture->texture_path, &texture->img.width, &texture->img.height);
	if (texture->texture_path)
		texture->texture_path = ft_allocate(0, FREE_ONE, texture->texture_path);
	if (!texture->img.img_ptr)
		return (error_msg(\
			"MLX Error", "Failed to load texture", texture->texture_path));
	texture->img.addr = mlx_get_data_addr(texture->img.img_ptr,
			&texture->img.bits_per_pixel, &texture->img.size_line,
			&texture->img.endian);
	return (SUCCESS);
}

static int	init_textures(t_program *prog, t_config *config)
{
	int	i;

	i = 0;
	while (i < DIR_COUNT)
	{
		if (load_texture(prog, &config->wall_textures[i]) == FAILURE)
			return (FAILURE);
		i++;
	}
	i = 0;
	while (i < prog->torch_frame)
	{
		if (load_texture(prog, &config->torch_texture[i]) == FAILURE)
			return (FAILURE);
		i++;
	}
	if (load_texture(prog, &config->door_texture) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

int	init_mlx_staff(t_program *prog)
{
	prog->mlx_ptr = mlx_init();
	if (!prog->mlx_ptr)
		return (error_msg("MLX Error", "Failed to initialize mlx ptr", NULL));
	prog->win_ptr = mlx_new_window(prog->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, TITLE);
	if (!prog->win_ptr)
		return (error_msg("MLX Error", "Failed to initialize win ptr", NULL));
	if (init_textures(prog, &prog->config) == FAILURE)
		return (FAILURE);
	if (init_screen_img(prog) == FAILURE)
		return (FAILURE);
	prog->config.floor_color.rgbt = create_argb(prog->config.floor_color);
	prog->config.ceiling_color.rgbt = create_argb(prog->config.ceiling_color);
	return (SUCCESS);
}

void	init_program(t_program *prog, char *av)
{
	ft_memset(prog, 0, sizeof(t_program));
	ft_allocate(0, INIT, prog);
	prog->config.file_path = av;
	prog->config.fd_file_path = -1;
	prog->config.player_pos = (t_point){-1, -1};
	prog->config.player_dir = NO_DIR;
	prog->minimap.ptr_to_screen_img = &prog->screen_img;
	prog->minimap.center.x = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	prog->minimap.center.y = (MINIMAP_SIZE / 2) + MINIMAP_MARGIN;
	prog->minimap.radius = MINIMAP_SIZE / 2;
}
