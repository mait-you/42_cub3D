/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_minimap_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:59:01 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/16 09:16:49 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	draw_player_indicator(t_program *prog, t_minimap *minimap)
{
	t_point	dir_end;
	int		dir_length;
	int		size;

	dir_length = PLAYER_SIZE + 1;
	dir_end.x = minimap->center.x + (prog->player.dir_x * dir_length);
	dir_end.y = minimap->center.y + (prog->player.dir_y * dir_length);
	size = PLAYER_SIZE;
	draw_circle(&prog->screen_img, minimap->center, size, PLAYER_IND_COLOR);
	size = PLAYER_SIZE - 1;
	draw_minimap_circle_border(minimap, size, 2, PLAYER_BORDER_COLOR);
	size = PLAYER_SIZE / 2;
	draw_circle(&prog->screen_img, dir_end, size, PLAYER_DIR_COLOR);
}

static void	draw_square_in_circle(\
	t_minimap *minimap, t_point size, t_point pos, unsigned int color)
{
	t_point	pixel;
	int		px;
	int		py;

	py = 0;
	while (py < size.y)
	{
		px = 0;
		while (px < size.x)
		{
			pixel.x = pos.x + px;
			pixel.y = pos.y + py;
			if (is_point_in_circle(\
				pixel, minimap->center, minimap->radius))
				put_pixel(minimap->ptr_to_screen_img, pixel, color);
			px++;
		}
		py++;
	}
}

static void	draw_map_cell_circular(\
	t_program *prog, t_minimap *minimap, t_point current, char cell)
{
	unsigned int	color;
	t_point			size;
	t_point			pos;
	t_point			current_pixel;

	color = VOID_COLOR;
	if (cell == CELL_WALL)
		color = WALL_COLOR;
	else if (cell == CELL_EMPTY)
		color = prog->config.floor_color.rgbt;
	else if (cell == CELL_DOOR)
		color = DOOR_COLOR;
	current_pixel.x = current.x * MINIMAP_SCALE;
	current_pixel.y = current.y * MINIMAP_SCALE;
	pos.x = current_pixel.x - minimap->offset.x + MINIMAP_MARGIN;
	pos.y = current_pixel.y - minimap->offset.y + MINIMAP_MARGIN;
	size = (t_point){MINIMAP_SCALE, MINIMAP_SCALE};
	if (cell == CELL_WALL)
		size = (t_point){MINIMAP_SCALE - 1, MINIMAP_SCALE - 1};
	draw_square_in_circle(minimap, size, pos, color);
}

static void	draw_minimap_cells(\
	t_program *prog, t_point start, t_point end, t_minimap *minimap)
{
	t_point	current;
	char	cell;

	if (start.x < 0)
		start.x = 0;
	if (start.y < 0)
		start.y = 0;
	if (end.x > prog->config.map.width)
		end.x = prog->config.map.width;
	if (end.y > prog->config.map.height)
		end.y = prog->config.map.height;
	current.y = start.y;
	while (current.y < end.y)
	{
		current.x = start.x;
		while (current.x < end.x)
		{
			cell = get_map_char(&prog->config.map, current);
			if (cell != CELL_SPACE)
				draw_map_cell_circular(prog, minimap, current, cell);
			current.x++;
		}
		current.y++;
	}
}

int	render_minimap(t_program *prog)
{
	t_minimap	*minimap;
	t_point		start;
	t_point		end;

	minimap = &prog->minimap;
	draw_circle(\
		&prog->screen_img, minimap->center, minimap->radius, VOID_COLOR);
	start.x = (int)prog->player.pos_x - (minimap->radius / MINIMAP_SCALE) - 1;
	start.y = (int)prog->player.pos_y - (minimap->radius / MINIMAP_SCALE) - 1;
	end.x = (int)prog->player.pos_x + (minimap->radius / MINIMAP_SCALE) + 2;
	end.y = (int)prog->player.pos_y + (minimap->radius / MINIMAP_SCALE) + 2;
	minimap->player_pixel.x = prog->player.pos_x * MINIMAP_SCALE;
	minimap->player_pixel.y = prog->player.pos_y * MINIMAP_SCALE;
	minimap->offset.x = minimap->player_pixel.x - minimap->radius;
	minimap->offset.y = minimap->player_pixel.y - minimap->radius;
	draw_minimap_cells(prog, start, end, minimap);
	draw_player_indicator(prog, minimap);
	draw_minimap_circle_border(minimap, minimap->radius + 1, 1, BORDER_1_COLOR);
	draw_minimap_circle_border(minimap, minimap->radius + 2, 1, BORDER_2_COLOR);
	draw_minimap_circle_border(minimap, minimap->radius + 3, 1, BORDER_3_COLOR);
	return (SUCCESS);
}
