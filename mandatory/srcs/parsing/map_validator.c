/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validator.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/10 10:11:58 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static int	get_map_dimensions(t_program *prog, char **map)
{
	int	y;
	int	x;
	int	width;
	int	height;

	y = 0;
	x = 0;
	width = 0;
	height = 0;
	if (!map)
		return (FAILURE);
	while (map[y])
	{
		x = ft_strlen(map[y]);
		if (x > width)
			width = x;
		y++;
		height = y;
	}
	prog->config.map.height = height;
	prog->config.map.width = width;
	if (height == 0 || width == 0)
		return (error_msg("Parse map", "Empty map", NULL));
	return (SUCCESS);
}

static char	get_map_char(char **map, int x, int y, int width, int height)
{
	if (y < 0 || y >= height)
		return (CELL_SPACE);
	if (x < 0 || x >= width || x >= (int)ft_strlen(map[y]))
		return (CELL_SPACE);
	return (map[y][x]);
}

static int	is_position_enclosed(t_program *prog, char **map, int x, int y)
{
	char	neighbors[4];
	int 	height;
	int 	width;

	height = prog->config.map.height;
	width = prog->config.map.width;
	if (get_map_char(map, x, y, width, height) != CELL_EMPTY)
		return (SUCCESS);
	neighbors[0] = get_map_char(map, x - 1, y, width, height);
	neighbors[1] = get_map_char(map, x + 1, y, width, height);
	neighbors[2] = get_map_char(map, x, y - 1, width, height);
	neighbors[3] = get_map_char(map, x, y + 1, width, height);
	if (neighbors[0] == CELL_SPACE || neighbors[1] == CELL_SPACE ||
		neighbors[2] == CELL_SPACE || neighbors[3] == CELL_SPACE)
		return (error_msg("Parse map", "Map not enclosed by walls", NULL));
	return (SUCCESS);
}

static int	validate_map_walls(t_program *prog, t_config *config)
{
	int	x;
	int	y;

	if (get_map_dimensions(prog, config->map.grid) == FAILURE)
		return (FAILURE);
	y = 0;
	while (y < config->map.height)
	{
		x = 0;
		while (x < config->map.width)
		{
			if (get_map_char(config->map.grid, x, y, \
				config->map.width, config->map.height) == CELL_EMPTY)
				if (is_position_enclosed(prog, config->map.grid, x, y) == FAILURE)
					return (FAILURE);
			x++;
		}
		y++;
	}
	if (is_position_enclosed(prog, config->map.grid,
			config->player_pos.x, config->player_pos.y) == FAILURE)
		return (FAILURE);
	return (SUCCESS);
}

int	validate_config(t_program *prog)
{
	int	ex;

	ex = SUCCESS;
	if (!prog->config.textures[NORTH].path)
		ex = error_msg("Error", "NO", "Missing texture definitions");
	if (!prog->config.textures[SOUTH].path)
		ex = error_msg("Error", "SO", "Missing texture definitions");
	if (!prog->config.textures[WEST].path)
		ex = error_msg("Error", "WE", "Missing texture definitions");
	if (!prog->config.textures[EAST].path)
		ex = error_msg("Error", "EA", "Missing texture definitions");
	if (prog->config.floor_color.r == -1)
		ex = error_msg("Error", "F", "Missing color definitions");
	if (prog->config.ceiling_color.r == -1)
		ex = error_msg("Error", "C", "Missing color definitions");
	if (!prog->config.map.grid)
		ex = error_msg("Error", "No map found", NULL);
	if (prog->config.player_pos.x == -1)
		ex = error_msg("Error", "No player position found", NULL);
	if (ex == SUCCESS)
		ex = validate_map_walls(prog, &prog->config);
	return (ex);
}
