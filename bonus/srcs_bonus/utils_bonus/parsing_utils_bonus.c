/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 10:53:59 by mait-you         ###   ########.fr       */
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
