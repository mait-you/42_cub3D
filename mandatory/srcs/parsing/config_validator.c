/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_validator.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 12:46:32 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

/*
 * Check if position is accessible
 */
static int	is_position_accessible(t_program *prog, t_map *map, t_point p)
{
	char	neighbors[4];
	// int		height;
	// int		width;

	// height = prog->config.map.height;
	// width = prog->config.map.width;
	(void)prog;

	neighbors[0] = get_map_char(map, (t_point){p.x - 1, p.y});
	neighbors[1] = get_map_char(map, (t_point){p.x + 1, p.y});
	neighbors[2] = get_map_char(map, (t_point){p.x, p.y - 1});
	neighbors[3] = get_map_char(map, (t_point){p.x, p.y + 1});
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

	p.y = -1;
	while (p.y++ < config->map.height)
	{
		p.x = -1;
		while (p.x++ < config->map.width)
		{
			cell = get_map_char(&config->map, p);
			if (cell == CELL_EMPTY)
			{
				if (is_position_accessible(prog, &config->map, p))
					return (error_msg(\
					"Parse map", "Map not enclosed by walls", NULL));
			}
		}
	}
	return (SUCCESS);
}

/*
 * Check if textures, colors, and basic fields exist
 */
static int	check_resources(t_program *prog)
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
	if (prog->config.floor_color.r == -1)
		result = error_msg("Error", "Floor color missing", NULL);
	if (prog->config.ceiling_color.r == -1)
		result = error_msg("Error", "Ceiling color missing", NULL);
	if (!prog->config.map.grid)
		result = error_msg("Error", "No map found", NULL);
	if (prog->config.player_pos.x == -1)
		result = error_msg("Error", "No player position found", NULL);
	return (result);
}

/*
 * Check if all config is complete and valid
 */
int	validate_config(t_program *prog)
{
	int	result;

	result = check_resources(prog);
	if (result != SUCCESS)
		return (result);
	if (is_position_accessible(\
		prog, &prog->config.map, prog->config.player_pos) == FAILURE)
		return (error_msg("Error", "Player position not accessible", NULL));
	return (validate_map(prog, &prog->config));
}
