/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debugging_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 12:12:03 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/09 12:59:12 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void print_debugging_info(t_program *prog)
{
	int i;

	printf("\033[2J\033[H");
	if (!prog)
	{
		printf("\033[31mError: prog is NULL\033[0m\n");
		return;
	}

	printf("\033[1;36m=== PROGRAM DEBUG INFO ===\n\n\033[0m");

	/* MLX and Window info */
	printf("\033[34m--- MLX & Window ---\n\033[0m");
	printf("mlx_ptr: %p\n", prog->mlx_ptr);
	printf("win_ptr: %p\n", prog->win_ptr);
	printf("screen_img initialized: %s\n",
		prog->screen_img.init ? "\033[32mYES\033[0m" : "\033[31mNO\033[0m");
	if (prog->screen_img.init)
	{
		printf("  - width: %d, height: %d\n", prog->screen_img.width, prog->screen_img.height);
		printf("  - bits_per_pixel: %d\n", prog->screen_img.bits_per_pixel);
	}
	printf("\n");

	/* File info */
	printf("\033[34m--- File Info ---\n\033[0m");
	printf("file_path: %s\n", prog->file_path ? prog->file_path : "\033[31mNULL\033[0m");
	printf("fd_file_path: %d\n", prog->fd_file_path);
	printf("\n");

	/* Map info */
	printf("\033[34m--- Map Info ---\n\033[0m");
	printf("map width: %d\n", prog->config.map.width);
	printf("map height: %d\n", prog->config.map.height);
	if (prog->config.map.grid)
		printf("map grid: %p\n", prog->config.map.grid);
	else
		printf("map grid: \033[31mNULL\033[0m\n");
	printf("\n");

	/* Player info */
	printf("\033[34m--- Player Info ---\n\033[0m");
	printf("position: (\033[33m%.3f\033[0m, \033[33m%.3f\033[0m)\n",
		prog->player.pos_x, prog->player.pos_y);
	printf("direction: (\033[33m%.3f\033[0m, \033[33m%.3f\033[0m)\n",
		prog->player.dir_x, prog->player.dir_y);
	printf("plane: (\033[33m%.3f\033[0m, \033[33m%.3f\033[0m)\n",
		prog->player.plane_x, prog->player.plane_y);
	printf("config player_pos: (\033[33m%d\033[0m, \033[33m%d\033[0m)\n",
		prog->config.player_pos.x, prog->config.player_pos.y);
	printf("config player_dir: %d\n", prog->config.player_dir);
	printf("\n");

	/* Colors info */
	printf("\033[34m--- Colors ---\n\033[0m");
	printf("floor color: R=%d G=%d B=%d (RGB: \033[35m0x%06X\033[0m)\n",
		prog->config.floor_color.r, prog->config.floor_color.g,
		prog->config.floor_color.b, prog->config.floor_color.rgbt);
	printf("ceiling color: R=%d G=%d B=%d (RGB: \033[35m0x%06X\033[0m)\n",
		prog->config.ceiling_color.r, prog->config.ceiling_color.g,
		prog->config.ceiling_color.b, prog->config.ceiling_color.rgbt);
	printf("\n");

	/* Textures info */
	printf("\033[34m--- Textures ---\n\033[0m");
	i = 0;
	while (i < DIR_COUNT)
	{
		printf("texture[%d]: %s\n", i,
			prog->config.textures[i].path ? prog->config.textures[i].path : "\033[31mNULL\033[0m");
		printf("  - initialized: %s\n",
			prog->config.textures[i].img.init ? "\033[32mYES\033[0m" : "\033[31mNO\033[0m");
		if (prog->config.textures[i].img.init)
			printf("  - size: %dx%d\n",
				prog->config.textures[i].img.width, prog->config.textures[i].img.height);
		i++;
	}
	printf("\n");

	/* Keys info */
	printf("\033[34m--- Key States ---\n\033[0m");
	printf("W: %s, S: %s, A: %s, D: %s\n",
		prog->keys.w ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m",
		prog->keys.s ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m",
		prog->keys.a ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m",
		prog->keys.d ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m");
	printf("LEFT: %s, RIGHT: %s\n",
		prog->keys.left ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m",
		prog->keys.right ? "\033[32mON\033[0m" : "\033[31mOFF\033[0m");
	printf("\n");

	/* Raycasting info */
	printf("\033[34m--- Raycasting ---\n\033[0m");
	printf("camera_x: %.3f\n", prog->raycasting.camera_x);
	printf("ray direction: (%.3f, %.3f)\n", prog->raycasting.raydir_x, prog->raycasting.raydir_y);
	printf("map position: (%d, %d)\n", prog->raycasting.map_x, prog->raycasting.map_y);
	printf("delta distances: (%.3f, %.3f)\n", prog->raycasting.delta_x, prog->raycasting.delta_y);
	printf("hit: %s, hit_door: %s\n",
		prog->raycasting.hit ? "\033[32mYES\033[0m" : "\033[31mNO\033[0m",
		prog->raycasting.hit_door ? "\033[32mYES\033[0m" : "\033[31mNO\033[0m");
	printf("side: %d, wall_dir: %d\n", prog->raycasting.side, prog->raycasting.wall_dir);
	printf("perp_wall_dist: %.3f\n", prog->raycasting.perp_wall_dist);
	printf("line_height: %d\n", prog->raycasting.line_height);
	printf("draw_start: %d, draw_end: %d\n", prog->raycasting.draw_start, prog->raycasting.draw_end);
	printf("\n");

	/* Time info */
	printf("\033[34m--- Timing ---\n\033[0m");
	printf("delta_time: %.6f\n", prog->delta_time);
	printf("prev_time: %.6f\n", prog->prev_time);
	printf("\n");

	/* Torch frame */
	printf("\033[34m--- Other ---\n\033[0m");
	printf("torch_frame: %d\n", prog->config.torch_frame);
	printf("\n");

	printf("\033[1;36m=== END DEBUG INFO ===\n\033[0m");
}
