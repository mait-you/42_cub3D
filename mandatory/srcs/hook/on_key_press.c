#include "../../includes/cub3d.h"

static int	player_movement(t_program *prog, int keycode)
{
	bool	moved;

	moved = false;
	if (keycode == KEY_W || keycode == KEY_S
		|| keycode == KEY_A || keycode == KEY_D)
		move_player(prog, keycode);

	if (moved)
		render_raycasting(prog);
	return (SUCCESS);
}

static int	camera_movement(t_program *prog, int keycode)
{
	bool	moved;

	moved = false;
	if (keycode == KEY_LEFT)
	{
		camera_rotation(prog, keycode);
		moved = true;
	}
	else
	{
		camera_rotation(prog, keycode);
		moved = true;
	}
	if (moved)
		render_raycasting(prog);

	return (SUCCESS);
}

int	on_key_press(int keycode, t_program *prog)
{
	if (keycode == KEY_ESC)
		cleanup_exit(prog);
	if (keycode == KEY_LEFT || keycode == KEY_RIGHT)
		camera_movement(prog, keycode);
	else
		player_movement(prog, keycode);

	return (SUCCESS);
}
