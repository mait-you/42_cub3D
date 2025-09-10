/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   on_game_update_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 18:48:30 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 12:59:47 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static int	is_wall(t_program *prog, double x, double y)
{
	const char	cell = prog->config.map.grid[(int)y][(int)x];
	int			i;

	if (cell == '0')
		return (0);
	if (cell == 'D')
	{
		i = 0;
		while (i < prog->number_of_doors)
		{
			if (prog->doors[i].door_pos.x == (int)x
				&& prog->doors[i].door_pos.y == (int)y)
			{
				return (prog->doors[i].door_progress < 0.5);
			}
			i++;
		}
	}
	return (1);
}

static int	check_corner_collision(t_program *prog, double nx, double ny)
{
	t_collision	collision;

	collision = prog->collision;
	collision.dx = 0.0;
	collision.dy = 0.0;
	collision.cell_x = (int)prog->player.pos_x;
	collision.cell_y = (int)prog->player.pos_y;
	collision.dx = nx - prog->player.pos_x;
	collision.dy = ny - prog->player.pos_y;
	if (collision.dx > 0)
		collision.corner_x = collision.cell_x + 1.0;
	else
		collision.corner_x = collision.cell_x + 0;
	if (collision.dy > 0)
		collision.corner_y = collision.cell_y + 1.0;
	else
		collision.corner_y = collision.cell_y + 0;
	collision.diff_x = nx - collision.corner_x;
	collision.diff_y = ny - collision.corner_y;
	collision.dist = sqrt(collision.diff_x * collision.diff_x + collision.diff_y
			* collision.diff_y);
	return (collision.dist < PLAYER_RADIUS);
}

void	player_moves(t_program *prog, double *new_pos_x, double *new_pos_y)
{
	if (prog->keys.w)
	{
		*new_pos_x += prog->player.dir_x * WALK_SPEED;
		*new_pos_y += prog->player.dir_y * WALK_SPEED;
	}
	else if (prog->keys.s)
	{
		*new_pos_x -= prog->player.dir_x * WALK_SPEED;
		*new_pos_y -= prog->player.dir_y * WALK_SPEED;
	}
	if (prog->keys.a)
	{
		*new_pos_x += prog->player.dir_y * WALK_SPEED;
		*new_pos_y -= prog->player.dir_x * WALK_SPEED;
	}
	else if (prog->keys.d)
	{
		*new_pos_x -= prog->player.dir_y * WALK_SPEED;
		*new_pos_y += prog->player.dir_x * WALK_SPEED;
	}
}

void	handle_player_movement(t_program *prog)
{
	double	new_pos_x;
	double	new_pos_y;

	new_pos_x = prog->player.pos_x;
	new_pos_y = prog->player.pos_y;
	player_moves(prog, &new_pos_x, &new_pos_y);
	if (prog->keys.left)
		camera_rotation(prog, KEY_LEFT);
	else if (prog->keys.right)
		camera_rotation(prog, KEY_RIGHT);
	if (!is_wall(prog, new_pos_x, prog->player.pos_y)
		&& !check_corner_collision(prog, new_pos_x, prog->player.pos_y))
		prog->player.pos_x = new_pos_x;
	if (!is_wall(prog, prog->player.pos_x, new_pos_y)
		&& !check_corner_collision(prog, prog->player.pos_x, new_pos_y))
		prog->player.pos_y = new_pos_y;
}

void	draw_torch(t_program *prog)
{
	static int	frame = 0;
	static int	counter = 0;
	t_texture	*texture;

	texture = &prog->config.torch_texture[frame];
	if (++counter > 7)
	{
		frame = (frame + 1) % prog->config.torch_frame;
		counter = 0;
	}
	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr,
		texture->img.img_ptr,
		1000, 250);
}

int	on_game_update(t_program *prog)
{
	mlx_clear_window(prog->mlx_ptr, prog->win_ptr);
	handle_player_movement(prog);
	draw_background(&prog->config, &prog->screen_img);
	render_door(prog);
	render_raycasting(prog);
	render_minimap(prog);
	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr,
		prog->screen_img.img_ptr, 0, 0);
	draw_torch(prog);
	if (1)
		print_debugging_info(prog);
	return (SUCCESS);
}
