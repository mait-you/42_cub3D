#include "../../includes/cub3d.h"

// bool valid_move_pos (t_config *config)
// {
// 	(void)config;
// 	return (true);
// }

// static int	player_movement(t_config *config, t_point *player_pos, int keycode)
// {
// 	if (keycode == KEY_W)
// 	{
// 		if (valid_move_pos(config))
// 			move_up(&config, &player_pos);
// 	}
// 	else if (keycode == KEY_A)
// 	{
// 		if (valid_move_pos(config))
// 			move_down(&config, &player_pos);
// 	}
// 	else if (keycode == KEY_S)
// 	{
// 		if (valid_move_pos(config))
// 			move_left(&config, &player_pos);
// 	}
// 	else if (keycode == KEY_D)
// 	{
// 		if (valid_move_pos(config))
// 			move_right(&config, &player_pos);
// 	}
// 	return (SUCCESS);
// }

int	on_key_press(int keycode, t_program *prog)
{
	if (keycode == KEY_ESC)
		cleanup_exit(prog);
	// player_movement(&prog->config, &prog->config.player_pos, keycode);

	// Plan movement (camera)

	return (SUCCESS);
}
