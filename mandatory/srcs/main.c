#include "../includes/cub3d.h"

int main(int ac, char **av)
{
	t_program	prog;

	if (parsing(&prog, ac, av) == FAILURE)
		cleanup_exit(&prog);
	if (init_mlx_staff(&prog) == FAILURE)
		cleanup_exit(&prog);
	if (draw_background(&prog, &prog.config, &prog.img_background) == FAILURE)
		cleanup_exit(&prog);
	if (init_player(&prog))
		cleanup_exit(&prog);
	print_config(&prog);
	printf("X = %f Y = %f\n", prog.player.pos_x, prog.player.pos_y);
	printf("height: %d\n", prog.config.map.height);
	printf("width: %d\n", prog.config.map.width);
	mlx_hook(prog.win_ptr, 17, 0, on_window_close, &prog);
	mlx_hook(prog.win_ptr, 2, 0, on_key_press, &prog);
	mlx_loop_hook(prog.mlx_ptr, on_game_update, &prog);
	mlx_loop(prog.mlx_ptr);
	cleanup_exit(&prog);
	return (FAILURE);
}
