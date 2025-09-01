/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 09:35:03 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Check if file ends with .cub
 */
static int	validate_file_extension(t_program *prog, char *filepath)
{
	char	*ext;

	if (!filepath)
		return (error_msg("Error", "Invalid file path", NULL));
	prog->file_path = ft_strtrim(filepath, WHITE_SPACES);
	ext = prog->file_path + ft_strlen(prog->file_path) - 4;
	if (ft_strncmp(ext, ".cub", 5))
		return (error_msg("Error", "File must have .cub extension", NULL));
	return (SUCCESS);
}

/*
 * Main parsing function
 */
int	parsing(t_program *prog, int ac, char **av)
{
	if (ac != 2)
		return (error_msg("Usage", "./cub3D <config_file.cub>", NULL));
	if (validate_file_extension(prog, av[1]) == FAILURE)
		return (FAILURE);
	if (parse_config_file(prog) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}
