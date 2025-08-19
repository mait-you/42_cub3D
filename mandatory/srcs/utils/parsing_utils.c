/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/10 10:11:58 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"


int	ft_close(int *fd)
{
	if (*fd == -1)
		return (FAILURE);
	close(*fd);
	*fd = -1;
	return (SUCCESS);
}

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

int count_args(char **words)
{
	int	l;

	l = 0;
	while (words  && words[l])
		l++;
	return (l);
}
