/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config_validator_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/14 15:39:54 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	is_door_pos_ver_or_hor(t_program *prog, t_map *map, t_point p)
{
	static int	i = -1;
	const char	neighbors[4] = {
		get_map_char(map, (t_point){p.x - 1, p.y}),
		get_map_char(map, (t_point){p.x + 1, p.y}),
		get_map_char(map, (t_point){p.x, p.y - 1}),
		get_map_char(map, (t_point){p.x, p.y + 1}),
	};

	i++;
	if (neighbors[0] == CELL_WALL && neighbors[1] == CELL_WALL)
	{
		prog->doors[i].door_pos = p;
		prog->doors[i].is_ver_hor = HORIZONTAL;
		return (SUCCESS);
	}
	if (neighbors[2] == CELL_WALL && neighbors[3] == CELL_WALL)
	{
		prog->doors[i].door_pos = p;
		prog->doors[i].is_ver_hor = VERTICAL;
		return (SUCCESS);
	}
	return (FAILURE);
}

static int	is_position_accessible(t_map *map, t_point p)
{
	char	neighbors[4];

	neighbors[0] = get_map_char(map, (t_point){p.x - 1, p.y});
	neighbors[1] = get_map_char(map, (t_point){p.x + 1, p.y});
	neighbors[2] = get_map_char(map, (t_point){p.x, p.y - 1});
	neighbors[3] = get_map_char(map, (t_point){p.x, p.y + 1});
	if (neighbors[0] == CELL_SPACE || neighbors[1] == CELL_SPACE
		|| neighbors[2] == CELL_SPACE || neighbors[3] == CELL_SPACE)
		return (FAILURE);
	return (SUCCESS);
}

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
			if (cell == CELL_EMPTY || cell == CELL_DOOR)
			{
				if (is_position_accessible(&config->map, p))
					return (error_msg("Map Error", \
						"Map not enclosed by walls", config->map.grid[p.y]));
			}
			if (cell == CELL_DOOR)
			{
				if (is_door_pos_ver_or_hor(prog, &config->map, p))
					return (error_msg("Map Error", \
						"Door must be between walls", config->map.grid[p.y]));
			}
		}
	}
	return (SUCCESS);
}

static void	check_resources(t_program *prog, int *result)
{
	if (!prog->config.wall_textures[NORTH].texture_path)
		*result = error_msg("Texture Error", "NO texture missing", NULL);
	if (!prog->config.wall_textures[SOUTH].texture_path)
		*result = error_msg("Texture Error", "SO texture missing", NULL);
	if (!prog->config.wall_textures[WEST].texture_path)
		*result = error_msg("Texture Error", "WE texture missing", NULL);
	if (!prog->config.wall_textures[EAST].texture_path)
		*result = error_msg("Texture Error", "EA texture missing", NULL);
	if (!prog->config.door_texture.texture_path)
		*result = error_msg("Texture Error", "DOOR texture missing", NULL);
	if (!prog->config.torch_texture[1].texture_path)
		*result = error_msg
			("Texture Error", "TORCH texture missing. unless 2", NULL);
	if (prog->config.floor_color.init == false)
		*result = error_msg("Color Error", "Floor color missing", NULL);
	if (prog->config.ceiling_color.init == false)
		*result = error_msg("Color Error", "Ceiling color missing", NULL);
	if (!prog->config.map.grid)
		*result = error_msg("Map Error", "No map found", NULL);
	if (prog->config.player_pos.x == -1)
		*result = error_msg("Map Error", "No player position found", NULL);
	if (prog->number_of_doors == 0)
		*result = error_msg("Map Error", "No Door found", NULL);
}

int	validate_config(t_program *prog)
{
	int	result;

	result = SUCCESS;
	check_resources(prog, &result);
	if (result != SUCCESS)
		return (result);
	if (is_position_accessible(&prog->config.map, prog->config.player_pos))
		return (error_msg("Map Error", "Player position not accessible", NULL));
	return (validate_map(prog, &prog->config));
}
