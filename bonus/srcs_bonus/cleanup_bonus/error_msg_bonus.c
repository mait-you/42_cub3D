/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_msg_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 10:08:44 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/14 08:56:59 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	print_prompt_once(void)
{
	static bool	printed = false;

	if (printed == false)
	{
		ft_putstr_fd(CUB3D_PROMPT, STDERR_FILENO);
		printed = true;
	}
}

static void	print_error_parts(
	const char *msg_type, const char *the_error, const char *msg)
{
	if (msg_type)
	{
		ft_putstr_fd("\e[1;33m", STDERR_FILENO);
		ft_putstr_fd((char *)msg_type, STDERR_FILENO);
	}
	if (the_error)
	{
		ft_putstr_fd(": \e[1;36m", STDERR_FILENO);
		ft_putstr_fd((char *)the_error, STDERR_FILENO);
	}
	if (msg)
	{
		ft_putstr_fd(": \e[90m`", STDERR_FILENO);
		if (!*msg)
			ft_putstr_fd(strerror(errno), STDERR_FILENO);
		else if (ft_strlen(msg) > 30)
		{
			write(STDERR_FILENO, msg, 30);
			ft_putstr_fd("...", STDERR_FILENO);
		}
		else
			ft_putstr_fd((char *)msg, STDERR_FILENO);
		ft_putstr_fd("`", STDERR_FILENO);
	}
}

int	error_msg(const char *msg_type, const char *the_error, const char *msg)
{
	print_prompt_once();
	print_error_parts(msg_type, the_error, msg);
	ft_putstr_fd("\e[0m\n", STDERR_FILENO);
	return (FAILURE);
}
