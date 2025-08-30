/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 10:08:47 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 10:32:37 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d_bonus.h"

int	main(int ac, char **av)
{
	t_program	prog;

	if (parsing(&prog, ac, av) == FAILURE)
		cleanup_exit(&prog);
	if (init_mlx_staff(&prog) == FAILURE)
		cleanup_exit(&prog);
	if (draw_background(&prog, &prog.config, &prog.img_background))
		cleanup_exit(&prog);
	if (init_player(&prog))
		cleanup_exit(&prog);
	mlx_hook(prog.win_ptr, 17, 0, on_window_close, &prog);
	mlx_hook(prog.win_ptr, 2, 0, on_key_press, &prog);
	mlx_hook(prog.win_ptr, 3, 0, on_key_release, &prog);
	mlx_loop_hook(prog.mlx_ptr, on_game_update, &prog);
	mlx_loop(prog.mlx_ptr);
	cleanup_exit(&prog);
	return (FAILURE);
}
