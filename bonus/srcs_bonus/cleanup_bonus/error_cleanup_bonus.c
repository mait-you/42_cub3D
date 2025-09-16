/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_cleanup_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:31:59 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/16 10:12:24 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	ft_free_args(char **str)
{
	int	i;

	if (!str)
		return ;
	i = 0;
	while (str && str[i])
	{
		str[i] = ft_allocate(0, FREE_ONE, str[i]);
		i++;
	}
	str = ft_allocate(0, FREE_ONE, str);
}

static void	destroy_images(t_program *prog, t_config *config)
{
	t_texture	*texture;
	int			i;

	texture = config->wall_textures;
	if (texture[NORTH].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, texture[NORTH].img.img_ptr);
	if (texture[SOUTH].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, texture[SOUTH].img.img_ptr);
	if (texture[WEST].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, texture[WEST].img.img_ptr);
	if (texture[EAST].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, texture[EAST].img.img_ptr);
	i = 0;
	while (i < prog->torch_frame)
	{
		if (config->torch_texture[i].img.img_ptr)
			mlx_destroy_image(\
				prog->mlx_ptr, config->torch_texture[i].img.img_ptr);
		i++;
	}
	if (config->door_texture.img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, config->door_texture.img.img_ptr);
	if (prog->mlx_ptr && prog->screen_img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, prog->screen_img.img_ptr);
}

static void	free_resources(t_program *prog, t_config *config)
{
	int	i;

	i = -1;
	while (++i < DIR_COUNT)
	{
		if (config->wall_textures[i].texture_path)
			ft_allocate(0, FREE_ONE, config->wall_textures[i].texture_path);
		config->wall_textures[i].texture_path = NULL;
	}
	if (config->file_path)
		config->file_path = ft_allocate(0, FREE_ONE, config->file_path);
	if (config->map.grid)
		ft_free_args(config->map.grid);
	if (prog->doors)
		prog->doors = ft_allocate(0, FREE_ONE, prog->doors);
	if (config->door_texture.texture_path)
		ft_allocate(0, FREE_ONE, config->door_texture.texture_path);
	i = -1;
	while (++i < prog->torch_frame)
	{
		if (config->torch_texture[i].texture_path)
			ft_allocate(0, FREE_ONE, config->torch_texture[i].texture_path);
		config->torch_texture[i].texture_path = NULL;
	}
	ft_allocate(0, FREE_ALL, NULL);
}

int	cleanup_exit(t_program *prog, int exit_code)
{
	t_config	*config;

	config = &prog->config;
	if (prog->config.fd_file_path != -1)
		close(prog->config.fd_file_path);
	prog->config.fd_file_path = -1;
	destroy_images(prog, &prog->config);
	if (prog->mlx_ptr && prog->win_ptr)
		mlx_destroy_window(prog->mlx_ptr, prog->win_ptr);
	free_resources(prog, config);
	if (exit_code != -1)
		exit(exit_code);
	return (FAILURE);
}
