/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parser_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/09 12:26:59 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Get red, green, blue numbers from text
 */
static int	parse_color_value(char *str)
{
	int		value;
	int		i;

	if (!str)
		return (error_msg("Parse color", "Color value is empty", str));
	i = 0;
	value = BLACK;
	while (str[i])
	{
		if (str[i] == '-')
			return (error_msg("Parse color", \
				"Invalid value: must be unsigned", str), NO_COLOR);
		if (str[i] < '0' || str[i] > '9')
			return (error_msg("Parse color", \
				"Invalid character: expected digit", str), NO_COLOR);
		value = value * 10 + (str[i] - '0');
		if (value > 255)
			return (error_msg("Parse color", \
				"Value out of range [0, 255]", str), NO_COLOR);
		i++;
	}
	return (value);
}

static int	parse_rgb_values(char *rgb_str, t_color *color)
{
	char	**values;
	char	*trimmed;
	int		i;
	int		rgb[3];

	values = ft_split(rgb_str, ',');
	if (count_args(values) != 3)
		return (ft_free_args(values),
			error_msg("Parse color", \
				"Color must have exactly 3 values", rgb_str));
	i = 0;
	while (i < 3)
	{
		trimmed = ft_strtrim(values[i], " ");
		rgb[i] = parse_color_value(trimmed);
		ft_allocate(0, ALLOCATE, trimmed);
		if (rgb[i] == NO_COLOR)
			return (ft_free_args(values), FAILURE);
		i++;
	}
	*color = (t_color){rgb[0], rgb[1], rgb[2], 0, 0, true};
	return (ft_free_args(values), SUCCESS);
}

/*
 * Save color for floor or ceiling
 */
static int	set_color_value(t_config *config, char *identifier, char *rgb_str)
{
	t_color	*target_color;

	if (!ft_strncmp(identifier, "F", 2))
		target_color = &config->floor_color;
	else if (!ft_strncmp(identifier, "C", 2))
		target_color = &config->ceiling_color;
	else
		return (error_msg("Parse color", "Invalid color identifier",
				identifier));
	if (target_color->init == true)
		return (error_msg("Parse color", "Duplicate color definition",
				identifier));
	return (parse_rgb_values(rgb_str, target_color));
}

/*
 * Read color from config line
 */
int	parse_color_line(t_program *prog, char *line)
{
	char	*parts[3];
	char	*trimmed_line;
	int		result;

	trimmed_line = ft_strtrim(line, " \n");
	parts[0] = ft_substr(trimmed_line, 0, 1);
	parts[1] = ft_strdup(trimmed_line + 2);
	parts[2] = NULL;
	if (count_args(parts) != 2)
		result = error_msg("Parse color", "wrong config", trimmed_line);
	else
		result = SUCCESS;
	trimmed_line = ft_allocate(0, FREE_ONE, trimmed_line);
	if (result == SUCCESS)
		result = set_color_value(&prog->config, parts[0], parts[1]);
	parts[0] = ft_allocate(0, FREE_ONE, parts[0]);
	parts[1] = ft_allocate(0, FREE_ONE, parts[1]);
	return (result);
}
