/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 15:20:32 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

int	is_emty_line(char *line)
{
	while (line && *line == ' ')
		line++;
	if (!*line || *line == '\n')
		return (SUCCESS);
	return (FAILURE);
}

int	skip_spaces(char **str)
{
	if (!str || !*str)
		return (FAILURE);
	while (**str == ' ')
		(*str)++;
	return (SUCCESS);
}

int	count_args(char **words)
{
	int	l;

	l = 0;
	while (words && words[l])
		l++;
	return (l);
}

char	get_map_char(char **map, t_point p, int width, int height)
{
	if (p.y < 0 || p.y >= height)
		return (CELL_SPACE);
	if (p.x < 0 || p.x >= width || p.x >= (int)ft_strlen(map[p.y]))
		return (CELL_SPACE);
	return (map[p.y][p.x]);
}

int	get_map_dimensions(t_program *prog, char **map)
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
		return (FAILURE);
	return (SUCCESS);
}
