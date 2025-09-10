/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parser_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 08:43:42 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Checks if a texture file path is valid
 */
static int	validate_texture_path(char *path, char *identifier)
{
	int		fd;
	char	*ext;

	if (!path)
		return (error_msg("Parse texture", identifier, "Empty texture path"));
	ext = path + ft_strlen(path) - 4;
	if (ft_strncmp(ext, ".xpm", 5))
		return (error_msg(\
			"Parse texture", "Texture must be `.xpm` file", path));
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (error_msg("Parse texture", "Cannot open texture file", ""));
	close(fd);
	return (SUCCESS);
}

/*
 * Sets texture path for one wall direction
 */
static int	set_texture_path(\
	t_program *prog, t_config *config, char *identifier, char *path)
{
	char	**target;

	if (prog->torch_frame >= TORCH_FRAME)
		return (error_msg("Parse texture", path, "Reched max frames [7]"));
	if (!ft_strncmp(identifier, "NO", 3))
		target = &config->wall_textures[NORTH].path;
	else if (!ft_strncmp(identifier, "SO", 3))
		target = &config->wall_textures[SOUTH].path;
	else if (!ft_strncmp(identifier, "WE", 3))
		target = &config->wall_textures[WEST].path;
	else if (!ft_strncmp(identifier, "EA", 3))
		target = &config->wall_textures[EAST].path;
	else if (!ft_strncmp(identifier, "DOOR", 5))
		target = &config->door_texture.path;
	else if (!ft_strncmp(identifier, "TORCH", 6))
		target = &config->torch_texture[prog->torch_frame++].path;
	else
		return (error_msg("Parse texture", identifier, "Invalid identifier"));
	if (*target)
		return (error_msg(\
			"Parse texture", identifier, "Duplicate texture definition"));
	if (validate_texture_path(path, identifier) == FAILURE)
		return (FAILURE);
	*target = ft_strdup(path);
	return (SUCCESS);
}

/*
 * Reads one line from config file and gets texture information
 */
int	parse_texture_line(t_program *prog, char *line)
{
	char	**parts;
	char	*trimmed_line;
	int		result;

	trimmed_line = ft_strtrim(line, " \n");
	parts = ft_split(trimmed_line, ' ');
	if (count_args(parts) != 2)
		result = error_msg("Parse texture", "wrong config", trimmed_line);
	else
		result = SUCCESS;
	trimmed_line = ft_allocate(0, FREE_ONE, trimmed_line);
	if (result == SUCCESS)
		result = set_texture_path(prog, &prog->config, parts[0], parts[1]);
	ft_free_args(parts);
	return (result);
}
