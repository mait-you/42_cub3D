/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_parser_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:19 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 14:12:19 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

/*
 * Make RGB color from red, green, blue values
 */
static int	create_rgb(t_color color)
{
	return ((color.r << 16) | (color.g << 8) | color.b);
}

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
	value = 0;
	while (str[i])
	{
		if (str[i] == '-')
			return (error_msg("Parse color", \
				"Invalid value: must be unsigned", str), -1);
		if (str[i] < '0' || str[i] > '9')
			return (error_msg("Parse color", \
				"Invalid character: expected digit", str), -1);
		value = value * 10 + (str[i] - '0');
		if (value > 255)
			return (error_msg("Parse color", \
				"Value out of range [0, 255]", str), -1);
		i++;
	}
	return (value);
}

static int	parse_rgb_values(char *rgb_str, t_color *color)
{
	char	**values;
	char	*trimmed_value;

	values = ft_split(rgb_str, ',');
	if (count_args(values) != 3)
		return (ft_free_args(values), \
			error_msg("Parse color", "Color must have exactly 3 values",
				rgb_str));
	trimmed_value = ft_strtrim(values[0], " ");
	color->r = parse_color_value(trimmed_value);
	trimmed_value = ft_allocate(0, ALLOCATE, trimmed_value);
	trimmed_value = ft_strtrim(values[1], " ");
	color->g = parse_color_value(trimmed_value);
	trimmed_value = ft_allocate(0, ALLOCATE, trimmed_value);
	trimmed_value = ft_strtrim(values[2], " ");
	color->b = parse_color_value(ft_strtrim(values[2], " "));
	trimmed_value = ft_allocate(0, ALLOCATE, trimmed_value);
	ft_free_args(values);
	if (color->r == -1 || color->g == -1 || color->b == -1)
		return (FAILURE);
	color->rgb = create_rgb(*color);
	return (SUCCESS);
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
	if (target_color->r != -1)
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
