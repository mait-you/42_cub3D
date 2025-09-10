/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debugging_2_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 12:12:03 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 10:38:20 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	player_plane_direction_debugging_info(\
	const t_config *config, const t_player *player)
{
	if (config->player_dir == NORTH)
		printf("  🧭 Direction: \e[34mNORTH\e[0m (%d)\n", config->player_dir);
	else if (config->player_dir == SOUTH)
		printf("  🧭 Direction: \e[31mSOUTH\e[0m (%d)\n", config->player_dir);
	else if (config->player_dir == EAST)
		printf("  🧭 Direction: \e[32mEAST\e[0m (%d)\n", config->player_dir);
	else if (config->player_dir == WEST)
		printf("  🧭 Direction: \e[33mWEST\e[0m (%d)\n", config->player_dir);
	else
		printf("  🧭 Direction: \e[35mUNKNOWN\e[0m (%d)\n", config->player_dir);
	printf("  ➡️  Direction Vector: x=\e[36m%.3f\e[0m, y=\e[36m%.3f\e[0m\n",
		player->dir_x,
		player->dir_y);
	printf("  📐 Camera Plane: x=\e[36m%.3f\e[0m, y=\e[36m%.3f\e[0m\n",
		player->plane_x,
		player->plane_y);
}

static void	player_keys_pressed_debugging_info(t_program *prog)
{
	printf("  🎮 Keys Pressed: ");
	if (prog->keys.w)
		printf("\e[32mW\e[0m ");
	if (prog->keys.s)
		printf("\e[31mS\e[0m ");
	if (prog->keys.a)
		printf("\e[33mA\e[0m ");
	if (prog->keys.d)
		printf("\e[34mD\e[0m ");
	if (prog->keys.left)
		printf("\e[35mLEFT\e[0m ");
	if (prog->keys.right)
		printf("\e[36mRIGHT\e[0m ");
	if (!prog->keys.w && !prog->keys.s && !prog->keys.a
		&& !prog->keys.d && !prog->keys.left && !prog->keys.right)
		printf("\e[90mNONE\e[0m");
	printf("\n");
}

void	player_debugging_info(t_program *prog)
{
	const t_config	*config = &prog->config;
	const t_player	*player = &prog->player;

	printf("\e[1;33m--- PLAYER INFO ---\e[0m\n");
	printf("  📍 Grid Position: x=\e[36m%d\e[0m, y=\e[36m%d\e[0m\n",
		config->player_pos.x,
		config->player_pos.y);
	printf("  📍 Real Position: x=\e[36m%.3f\e[0m, y=\e[36m%.3f\e[0m\n",
		player->pos_x,
		player->pos_y);
	player_plane_direction_debugging_info(config, player);
	player_keys_pressed_debugging_info(prog);
	printf("  ⏱️  Delta Time: \e[36m%.6f\e[0m\n", prog->delta_time);
	printf("  🕐 Previous Time: \e[36m%.6f\e[0m\n", prog->prev_time);
	printf("  🚪 Number of Doors: \e[35m%d\e[0m\n", prog->number_of_doors);
	printf("  🔥 Torch Frame: \e[33m%d\e[0m/\e[33m%d\e[0m\n", \
		prog->torch_frame, TORCH_FRAME - 1);
}

void	map_debugging_info(t_program *prog)
{
	const t_config	*config = &prog->config;

	printf("\e[1;33m--- COLORS INFO ---\e[0m\n");
	printf("\e[1;36m🗺️  Map:\e[0m\n");
	printf("  📏 Size: %dx%d\n", config->map.width, config->map.height);
	if (config->map.grid)
		printf("  🔗 Grid pointer: %s\n", "\e[32m✓ Valid\e[0m");
	else
		printf("  🔗 Grid pointer: %s\n", "\e[31m✗ not Valid");
}
