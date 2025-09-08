/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 12:52:13 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Add new line to map grid
 */
static int	add_map_line(t_config *config, char *line, int y)
{
	char	**current_map;
	int		i;
	int		trim_len;

	trim_len = ft_strlen(line);
	while (trim_len > 0 && line[trim_len - 1] == CELL_SPACE)
		trim_len--;
	current_map = (char **)ft_allocate(\
		(y + 1) * sizeof(char *), ALLOCATE, NULL);
	i = -1;
	while (++i < y && config->map.grid && config->map.grid[i])
		current_map[i] = config->map.grid[i];
	current_map[i] = ft_substr(line, 0, trim_len);
	if (config->map.grid)
		ft_allocate(0, FREE_ONE, config->map.grid);
	config->map.grid = current_map;
	return (SUCCESS);
}

/*
 * Save player starting position and direction
 */
static int	process_player_position(t_program *prog, char c, int x, int y)
{
	t_config	*config;

	config = &prog->config;
	if (config->player_pos.x != -1 && config->player_pos.y != -1)
		return (error_msg(\
			"Parse map", "Multiple player positions found", NULL));
	config->player_pos.x = x;
	config->player_pos.y = y;
	if (c == CELL_PLAYER_N)
		config->player_dir = NORTH;
	else if (c == CELL_PLAYER_S)
		config->player_dir = SOUTH;
	else if (c == CELL_PLAYER_E)
		config->player_dir = EAST;
	else if (c == CELL_PLAYER_W)
		config->player_dir = WEST;
	return (SUCCESS);
}

/*
 * Check if map line has only valid characters
 */
static int	validate_map_line(char *line)
{
	static bool	emty_line_in_map = false;
	int			i;

	i = 0;
	skip_spaces(&line);
	if (!*line)
		emty_line_in_map = true;
	while (line[i])
	{
		if (!ft_strchr("01 NSEWD", line[i]))
			return (error_msg("Parse map", "Invalid character in map", line));
		i++;
	}
	if (*line && emty_line_in_map)
		return (error_msg("Error", "empty lines", NULL));
	return (SUCCESS);
}

/*
 * Read one map line and process it
 */
int	parse_map_line(t_program *prog, char *line)
{
	int		x;

	line[ft_strcspn(line, "\n")] = '\0';
	if (validate_map_line(line) == FAILURE)
		return (FAILURE);
	x = 0;
	while (line[x])
	{
		if (ft_strchr("NSEW", line[x]))
		{
			if (process_player_position(\
				prog, line[x], x, prog->config.map.height) == FAILURE)
				return (FAILURE);
			line[x] = '0';
		}
		if (line[x] == CELL_DOOR)
			prog->number_of_doors++;
		if (++x > prog->config.map.width)
			prog->config.map.width = x;
	}
	add_map_line(&prog->config, line, ++prog->config.map.height);
	prog->doors = (t_door *)ft_allocate(\
		(prog->number_of_doors * 1) * sizeof(t_door), ALLOCATE, NULL);
	return (SUCCESS);
}
