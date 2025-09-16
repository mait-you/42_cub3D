/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parser_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/16 09:47:47 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	validate_texture_path(char *identifier, char *texture_path)
{
	int		fd;
	char	*ext;

	if (!texture_path)
		return (error_msg("Texture Error", "Empty texture path", identifier));
	if (ft_strlen(texture_path) < 4)
		return (error_msg
			("Texture Errorr", "Texture file name too short", identifier));
	ext = texture_path + ft_strlen(texture_path) - 4;
	if (ft_strncmp(ext, ".xpm", 5))
		return (error_msg(\
			"Texture Error", "Texture must be `.xpm` file", identifier));
	fd = open(texture_path, O_RDONLY);
	if (fd == -1)
		return (error_msg(\
			"Texture Error", "Cannot open texture file", identifier));
	close(fd);
	return (SUCCESS);
}

static int	set_texture_path(\
	t_program *prog, t_config *config, char *identifier, char *texture_path)
{
	char	**target_path;

	if (!ft_strncmp(identifier, "NO", 3))
		target_path = &config->wall_textures[NORTH].texture_path;
	else if (!ft_strncmp(identifier, "SO", 3))
		target_path = &config->wall_textures[SOUTH].texture_path;
	else if (!ft_strncmp(identifier, "WE", 3))
		target_path = &config->wall_textures[WEST].texture_path;
	else if (!ft_strncmp(identifier, "EA", 3))
		target_path = &config->wall_textures[EAST].texture_path;
	else if (!ft_strncmp(identifier, "DOOR", 5))
		target_path = &config->door_texture.texture_path;
	else if (!ft_strncmp(identifier, "TORCH", 6))
		target_path = &config->torch_texture[prog->torch_frame++].texture_path;
	else
		return (error_msg("Texture Error", "Invalid identifier", identifier));
	if (*target_path)
		return (error_msg(\
			"Texture Error", "Duplicate texture definition", identifier));
	if (validate_texture_path(identifier, texture_path) == FAILURE)
		return (FAILURE);
	*target_path = ft_strdup(texture_path);
	return (SUCCESS);
}

int	parse_texture_line(t_program *prog, char *line)
{
	char	**parts;
	char	*trimmed_line;
	int		result;

	trimmed_line = ft_strtrim(line, " \n");
	parts = ft_split(trimmed_line, ' ');
	if (count_args(parts) != 2)
		result = error_msg("Texture Error", "Wrong config", trimmed_line);
	else
		result = SUCCESS;
	trimmed_line = ft_allocate(0, FREE_ONE, trimmed_line);
	if (prog->torch_frame >= TORCH_FRAME)
		result = error_msg("Texture Error", "Reched max frames [7]", parts[1]);
	if (result == SUCCESS)
		result = set_texture_path(prog, &prog->config, parts[0], parts[1]);
	ft_free_args(parts);
	return (result);
}
