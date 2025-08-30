/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_validator_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 14:24:16 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Find map width and height
 */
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

/*
 * Get character at map position
 */
static char	get_map_char(char **map, t_point p, int width, int height)
{
	if (p.y < 0 || p.y >= height)
		return (CELL_SPACE);
	if (p.x < 0 || p.x >= width || p.x >= (int)ft_strlen(map[p.y]))
		return (CELL_SPACE);
	return (map[p.y][p.x]);
}

/*
 * Check if position is closed by walls
 */
static int	is_position_enclosed(t_program *prog, char **map, t_point p)
{
	char	neighbors[4];
	int		height;
	int		width;

	height = prog->config.map.height;
	width = prog->config.map.width;
	if (get_map_char(map, p, width, height) != CELL_EMPTY)
		return (SUCCESS);
	neighbors[0] = get_map_char(map, (t_point){p.x - 1, p.y}, width, height);
	neighbors[1] = get_map_char(map, (t_point){p.x + 1, p.y}, width, height);
	neighbors[2] = get_map_char(map, (t_point){p.x, p.y - 1}, width, height);
	neighbors[3] = get_map_char(map, (t_point){p.x, p.y + 1}, width, height);
	if (neighbors[0] == CELL_SPACE || neighbors[1] == CELL_SPACE
		|| neighbors[2] == CELL_SPACE || neighbors[3] == CELL_SPACE)
		return (error_msg("Parse map", "Map not enclosed by walls", NULL));
	return (SUCCESS);
}

/*
 * Check if map is surrounded by walls
 */
static int	validate_map_walls(t_program *prog, t_config *config)
{
	t_point	p;

	if (get_map_dimensions(prog, config->map.grid) == FAILURE)
		return (FAILURE);
	p.y = 0;
	while (p.y < config->map.height)
	{
		p.x = 0;
		while (p.x < config->map.width)
		{
			if (get_map_char(config->map.grid, p, \
				config->map.width, config->map.height) == CELL_EMPTY)
				if (is_position_enclosed(prog, config->map.grid, p) == FAILURE)
					return (FAILURE);
			p.x++;
		}
		p.y++;
	}
	if (is_position_enclosed(prog, config->map.grid, config->player_pos))
		return (FAILURE);
	return (SUCCESS);
}

/*
 * Check if all config is complete
 */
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
