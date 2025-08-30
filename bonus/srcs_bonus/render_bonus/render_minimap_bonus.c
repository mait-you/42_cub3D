/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_minimap_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:59:01 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 20:07:46 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

void	draw_player_indicator(t_program *prog, t_minimap *minimap)
{
	t_point	center;
	t_point	dir_end;
	t_point player_pos;
	int		dir_length;

	center.x = MINIMAP_WIDTH / 2;
	center.y = MINIMAP_HEIGHT / 2;
	player_pos.x = center.x - PLAYER_SIZE / 2;
	player_pos.y = center.y - PLAYER_SIZE / 2;
	draw_square(\
		&minimap->minimap_img, player_pos, minimap->player, PLAYER_SIZE);
	dir_length = PLAYER_SIZE * 2;
	dir_end.x = center.x + (prog->player.dir_x * dir_length);
	dir_end.y = center.y + (prog->player.dir_y * dir_length);
	put_pixel(
			&minimap->minimap_img,
			dir_end.x, dir_end.y,
			0xFFFFFF);
}

void	draw_map_cell(t_config *config, t_minimap *minimap, int x, int y)
{
	unsigned int	color;
	t_point			pos;
	char			**map;
	char			cell;

	map = config->map.grid;
	cell = get_map_char(\
		config->map.grid,
		(t_point){x, y}, config->map.width, config->map.height);
	if (cell == CELL_SPACE)
		return ;
	if (cell == CELL_WALL)
		color = minimap->wall;
	else if (cell == CELL_EMPTY)
		color = minimap->floor;
	else
		color = minimap->space;
	pos.x = (x * MINIMAP_SCALE) - minimap->offset.x;
	pos.y = (y * MINIMAP_SCALE) - minimap->offset.y;
	if (pos.x + MINIMAP_SCALE > 0 && pos.x < MINIMAP_WIDTH &&
		pos.y + MINIMAP_SCALE > 0 && pos.y < MINIMAP_HEIGHT)
		draw_square(&minimap->minimap_img, pos, color, MINIMAP_SCALE);
}

void	fill_minimap(t_program *prog, t_config *config, t_minimap *minimap)
{
	int	x;
	int	y;

	minimap->offset.x = \
		(prog->player.pos_x * MINIMAP_SCALE) - (MINIMAP_WIDTH / 2);
	minimap->offset.y = \
		(prog->player.pos_y * MINIMAP_SCALE) - (MINIMAP_HEIGHT / 2);
	clear_image(&minimap->minimap_img, minimap->space,
		(t_point){0, 0},
		(t_point){MINIMAP_WIDTH, MINIMAP_HEIGHT});
	y = 0;
	while (y < config->map.height)
	{
		x = 0;
		while (x < config->map.width)
		{
			draw_map_cell(config, minimap, x, y);
			x++;
		}
		y++;
	}
	draw_player_indicator(prog, minimap);
}

int	render_minimap(t_program *prog)
{
	fill_minimap(prog, &prog->config, &prog->minimap);
	mlx_put_image_to_window(prog->mlx_ptr, prog->win_ptr,
		prog->minimap.minimap_img.img_ptr, 20, 20);
	return (SUCCESS);
}
