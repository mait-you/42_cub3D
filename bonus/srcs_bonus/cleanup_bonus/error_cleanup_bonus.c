/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_cleanup_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 17:31:59 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 08:42:57 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	error_cleanup_exit(
	t_program *prog, char *msg_type, char *the_error, char *msg)
{
	error_msg(msg_type, the_error, msg);
	cleanup_exit(prog);
}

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

void	destroy_images(t_program *prog, t_config *config)
{
	int	i;

	if (config->wall_textures[NORTH].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, config->wall_textures[NORTH].img.img_ptr);
	if (config->wall_textures[SOUTH].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, config->wall_textures[SOUTH].img.img_ptr);
	if (config->wall_textures[WEST].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, config->wall_textures[WEST].img.img_ptr);
	if (config->wall_textures[EAST].img.img_ptr)
		mlx_destroy_image(prog->mlx_ptr, config->wall_textures[EAST].img.img_ptr);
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

void	cleanup_exit(t_program *prog)
{
	t_config	*config;

	config = &prog->config;
	if (prog->file_path)
		prog->file_path = ft_allocate(0, FREE_ONE, prog->file_path);
	if (prog->doors)
		prog->doors = ft_allocate(0, FREE_ONE, prog->doors);
	destroy_images(prog, &prog->config);
	if (prog->mlx_ptr && prog->win_ptr)
		mlx_destroy_window(prog->mlx_ptr, prog->win_ptr);
	if (prog->fd_file_path != -1)
		close(prog->fd_file_path);
	prog = ft_allocate(0, FREE_ALL, NULL);
	exit(FAILURE);
}
