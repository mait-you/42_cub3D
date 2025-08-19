#include "../../includes/cub3d.h"

// static int	update_player_pos(t_config *config, t_point *player_pos, int keycode)
// {
// 	return (SUCCESS);
// }

int	on_key_press(int keycode, t_program *prog)
{
	if (keycode == KEY_ESC)
		cleanup_exit(prog);
	// update_player_pos(&prog->config, &prog->config.player_pos, keycode);
	return (SUCCESS);
}
