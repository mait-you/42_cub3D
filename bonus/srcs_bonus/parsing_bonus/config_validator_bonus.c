/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_validator_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 01:25:20 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	is_door_pos_ver_or_hor(t_program *prog, char **map, t_point p)
{
	static int i = -1;
	char	neighbors[4];
	int		height;
	int		width;

	i++;
	height = prog->config.map.height;
	width = prog->config.map.width;
	neighbors[0] = get_map_char(map, (t_point){p.x - 1, p.y}, width, height);
	neighbors[1] = get_map_char(map, (t_point){p.x + 1, p.y}, width, height);
	neighbors[2] = get_map_char(map, (t_point){p.x, p.y - 1}, width, height);
	neighbors[3] = get_map_char(map, (t_point){p.x, p.y + 1}, width, height);
	if (neighbors[0] == CELL_WALL && neighbors[1] == CELL_WALL
		&& neighbors[2] == CELL_EMPTY && neighbors[3] == CELL_EMPTY )
	{
		prog->doors[i].door_pos = p;
		prog->doors[i].is_ver_hor = HORIZONTAL;
		return (SUCCESS);
	}

	if (neighbors[2] == CELL_WALL && neighbors[3] == CELL_WALL
		&& neighbors[0] == CELL_EMPTY && neighbors[1] == CELL_EMPTY)
	{
		prog->doors[i].door_pos = p;
		prog->doors[i].is_ver_hor = VERTICAL;
		return (SUCCESS);
	}
	return (FAILURE);
}

/*
 * Check if position is accessible
 */
static int	is_position_accessible(t_program *prog, char **map, t_point p)
{
	char	neighbors[4];
	int		height;
	int		width;

	height = prog->config.map.height;
	width = prog->config.map.width;

	neighbors[0] = get_map_char(map, (t_point){p.x - 1, p.y}, width, height);
	neighbors[1] = get_map_char(map, (t_point){p.x + 1, p.y}, width, height);
	neighbors[2] = get_map_char(map, (t_point){p.x, p.y - 1}, width, height);
	neighbors[3] = get_map_char(map, (t_point){p.x, p.y + 1}, width, height);

	if (neighbors[0] == CELL_SPACE || neighbors[1] == CELL_SPACE
		|| neighbors[2] == CELL_SPACE || neighbors[3] == CELL_SPACE)
		return (FAILURE);
	return (SUCCESS);
}

/*
 * Check if map is properly enclosed and doors are valid
 */
static int	validate_map(t_program *prog, t_config *config)
{
	t_point	p;
	char	cell;

	p.y = 0;
	while (p.y < config->map.height)
	{
		p.x = 0;
		while (p.x < config->map.width)
		{
			cell = get_map_char(config->map.grid, p,
				config->map.width, config->map.height);

			if (cell == CELL_EMPTY || cell == CELL_DOOR)
			{
				if (is_position_accessible(prog, config->map.grid, p))
					return (error_msg(\
					"Parse map", "Map not enclosed by walls", NULL));
			}

			if (cell == CELL_DOOR)
			{
				if (is_door_pos_ver_or_hor(prog, config->map.grid, p))
					return (error_msg(\
					"Parse map", "Door must be between walls", NULL));
			}
			p.x++;
		}
		p.y++;
	}
	return (SUCCESS);
}

/*
 * Check if all config is complete and valid
 */
int	validate_config(t_program *prog)
{
	int	result;

	result = SUCCESS;

	if (!prog->config.textures[NORTH].path)
		result = error_msg("Error", "NO texture missing", NULL);
	if (!prog->config.textures[SOUTH].path)
		result = error_msg("Error", "SO texture missing", NULL);
	if (!prog->config.textures[WEST].path)
		result = error_msg("Error", "WE texture missing", NULL);
	if (!prog->config.textures[EAST].path)
		result = error_msg("Error", "EA texture missing", NULL);
	if (!prog->config.door_texture.path)
		result = error_msg("Error", "DOOR texture missing", NULL);

	if (prog->config.floor_color.r == -1)
		result = error_msg("Error", "Floor color missing", NULL);
	if (prog->config.ceiling_color.r == -1)
		result = error_msg("Error", "Ceiling color missing", NULL);

	if (!prog->config.map.grid)
		result = error_msg("Error", "No map found", NULL);
	else if (get_map_dimensions(prog, prog->config.map.grid) == FAILURE)
		return (error_msg("Parse map", "Empty map", NULL));

	if (prog->config.player_pos.x == -1)
		result = error_msg("Error", "No player position found", NULL);
	else if (is_position_accessible(\
		prog, prog->config.map.grid, prog->config.player_pos) == FAILURE)
		return (error_msg("Error", "Player position not accessible", NULL));

	if (result == SUCCESS)
		result = validate_map(prog, &prog->config);

	return (result);
}
