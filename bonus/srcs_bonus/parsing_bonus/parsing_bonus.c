/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/14 14:14:45 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Check if file ends with .cub
 */
static int	validate_file_extension(t_program *prog)
{
	const char	*file_path = prog->config.file_path;
	char		*extension;

	if (!*file_path)
		return (error_msg("File Error", "No file given", " "));
	if (ft_strlen(file_path) < 4)
		return (error_msg
			("File Error", "File name too short", file_path));
	extension = prog->config.file_path + ft_strlen(file_path) - 4;
	if (ft_strncmp(extension, ".cub", 5))
		return (error_msg
			("File Error", "Wrong file extension", "need .cub file"));
	return (SUCCESS);
}

int	parsing(t_program *prog, int ac)
{
	if (ac != 2)
		return (error_msg("Usage", NULL, "./cub3D_bonus <config_file.cub>"));
	if (validate_file_extension(prog) == FAILURE)
		return (FAILURE);
	if (parse_config_file(prog) == FAILURE)
		return (FAILURE);
	prog->doors = (t_door *)ft_allocate(\
		(prog->number_of_doors + 1) * sizeof(t_door), ALLOCATE, NULL);
	if (validate_config(prog) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}
