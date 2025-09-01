/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 10:08:47 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 13:42:10 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes_bonus/cub3d_bonus.h"

int	main(int ac, char **av)
{
	t_program	prog;

	if (init_program(&prog) == FAILURE)
		return (FAILURE);
	if (parsing(&prog, ac, av) == FAILURE)
		cleanup_exit(&prog);
	initialize_doors(&prog);
	if (init_mlx_staff(&prog) == FAILURE)
		cleanup_exit(&prog);
	if (init_player(&prog))
		cleanup_exit(&prog);
	mlx_hook(prog.win_ptr, 17, 1L << 17, on_window_close, &prog);
	mlx_hook(prog.win_ptr, 2, 1L << 0, on_key_press, &prog);
	mlx_hook(prog.win_ptr, 3, 1L << 1, on_key_release, &prog);
	mlx_hook(prog.win_ptr, 6, 1L << 6, on_mouse_move, &prog);
#ifdef __linux__
	mlx_hook(prog.win_ptr, 7, 1L << 4, on_mouse_enter, &prog); // EnterNotify
	mlx_hook(prog.win_ptr, 8, 1L << 5, on_mouse_leave, &prog);  // LeaveNotify

	mlx_hook(prog.win_ptr, 9, 1L << 21, on_mouse_enter, &prog); // FocusIn
	mlx_hook(prog.win_ptr, 10, 1L << 21, on_mouse_leave, &prog); // FocusOut
#endif
	mlx_loop_hook(prog.mlx_ptr, on_game_update, &prog);
	mlx_loop(prog.mlx_ptr);
	cleanup_exit(&prog);
	return (FAILURE);
}
