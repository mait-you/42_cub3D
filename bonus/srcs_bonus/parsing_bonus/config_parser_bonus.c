/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_parser_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 14:45:45 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	is_texture_line(char *line)
{
	skip_spaces(&line);
	return (ft_strncmp(line, "NO", 2) == 0 \
			|| ft_strncmp(line, "SO", 2) == 0 \
			|| ft_strncmp(line, "WE", 2) == 0 \
			|| ft_strncmp(line, "EA", 2) == 0 \
			|| ft_strncmp(line, "DOOR", 4) == 0 \
			|| ft_strncmp(line, "TORCH", 5) == 0);
}

static int	is_color_line(char *line)
{
	skip_spaces(&line);
	return (*line == 'F' || *line == 'C');
}

static int	process_config_line(t_program *prog, char *line)
{
	static bool	map_started = false;

	if (map_started == false && is_empty_line(line) == SUCCESS)
		return (SUCCESS);
	if (map_started)
	{
		if (is_texture_line(line) || is_color_line(line))
			return (error_msg("Error", "Map must be the last element", NULL));
		return (parse_map_line(prog, line));
	}
	if (is_texture_line(line))
		return (parse_texture_line(prog, line));
	if (is_color_line(line))
		return (parse_color_line(prog, line));
	map_started = true;
	return (parse_map_line(prog, line));
}

int	parse_config_file(t_program *prog)
{
	const char	*file_path = prog->config.file_path;
	char		*line;

	prog->config.fd_file_path = open(file_path, O_RDONLY);
	if (prog->config.fd_file_path == -1)
		return (error_msg("File Error", "Cannot open file", file_path));
	line = get_next_line(prog->config.fd_file_path);
	while (line)
	{
		if (process_config_line(prog, line) == FAILURE)
		{
			line = ft_allocate(0, FREE_ONE, line);
			close(prog->config.fd_file_path);
			prog->config.fd_file_path = -1;
			return (FAILURE);
		}
		ft_allocate(0, FREE_ONE, line);
		line = get_next_line(prog->config.fd_file_path);
		prog->config.lines_offset++;
	}
	close(prog->config.fd_file_path);
	prog->config.fd_file_path = -1;
	return (SUCCESS);
}
