/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/14 13:24:23 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	add_map_line(t_config *config, char *line)
{
	char	**current_map;
	int		y;
	int		trim_len;

	config->map.height++;
	current_map = (char **)ft_allocate(\
		(config->map.height + 1) * sizeof(char *), ALLOCATE, NULL);
	y = -1;
	while (++y < config->map.height && config->map.grid && config->map.grid[y])
		current_map[y] = config->map.grid[y];
	trim_len = ft_strlen(line);
	while (trim_len > 0 && line[trim_len - 1] == CELL_SPACE)
		trim_len--;
	current_map[y] = ft_substr(line, 0, trim_len);
	if (config->map.grid)
		ft_allocate(0, FREE_ONE, config->map.grid);
	config->map.grid = current_map;
	return (SUCCESS);
}

static int	process_player_position(t_program *prog, char cell, int x, int y)
{
	t_config	*config;

	config = &prog->config;
	if (config->player_pos.x != -1 || config->player_pos.y != -1)
		return (error_msg(\
			"Map Error", "Multiple player positions found", NULL));
	config->player_pos.x = x;
	config->player_pos.y = y;
	if (cell == CELL_PLAYER_N)
		config->player_dir = NORTH;
	else if (cell == CELL_PLAYER_S)
		config->player_dir = SOUTH;
	else if (cell == CELL_PLAYER_E)
		config->player_dir = EAST;
	else if (cell == CELL_PLAYER_W)
		config->player_dir = WEST;
	return (SUCCESS);
}

static int	validate_map_line(char *line)
{
	static bool	emty_line_in_map = false;
	int			i;

	i = 0;
	if (is_empty_line(line) == SUCCESS)
		emty_line_in_map = true;
	while (line[i])
	{
		if (!ft_strchr("01 NSEWD", line[i]))
			return (error_msg("Map Error", "Invalid character in map", line));
		i++;
	}
	if (*line && emty_line_in_map)
		return (error_msg("Map Error", "empty lines", NULL));
	return (SUCCESS);
}

int	parse_map_line(t_program *prog, char *line)
{
	int		x;

	line[ft_strcspn(line, "\n")] = 0;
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
		else if (line[x] == CELL_DOOR)
			prog->number_of_doors++;
		x++;
		if (x > prog->config.map.width)
			prog->config.map.width = x;
	}
	add_map_line(&prog->config, line);
	return (SUCCESS);
}
