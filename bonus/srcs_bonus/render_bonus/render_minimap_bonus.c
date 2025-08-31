/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_minimap_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/30 16:59:01 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/31 15:06:58 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	draw_player_indicator(t_program *prog, t_minimap *minimap)
{
	t_point	center;
	t_point	dir_end;
	int		dir_length;

	center.x = minimap->radius + MINIMAP_MARGIN;
	center.y = minimap->radius + MINIMAP_MARGIN;
	draw_circle(&prog->screen_img, center, PLAYER_SIZE, minimap->player);
	dir_length = PLAYER_SIZE + 1;
	dir_end.x = center.x + (prog->player.dir_x * dir_length);
	dir_end.y = center.y + (prog->player.dir_y * dir_length);
	draw_circle(&prog->screen_img, dir_end, PLAYER_SIZE - 2, minimap->player);
}

static void	draw_square_in_circle(\
	t_program *prog, int size, t_point pos, unsigned int color)
{
	t_point	pixel;
	int		px;
	int		py;

	py = 0;
	while (py < size)
	{
		px = 0;
		while (px < size)
		{
			pixel.x = pos.x + px;
			pixel.y = pos.y + py;
			if (is_point_in_circle(\
				pixel, prog->minimap.center, prog->minimap.radius))
			{
				if (pixel.x >= MINIMAP_MARGIN
					&& pixel.x < MINIMAP_SIZE + MINIMAP_MARGIN
					&& pixel.y >= MINIMAP_MARGIN
					&& pixel.y < MINIMAP_SIZE + MINIMAP_MARGIN)
					put_pixel(&prog->screen_img, pixel.x, pixel.y, color);
			}
			px++;
		}
		py++;
	}
}

static void	draw_map_cell_circular(\
	t_program *prog, t_minimap *minimap, int x, int y)
{
	unsigned int	color;
	t_point			pos;
	char			cell;

	color = minimap->space;
	cell = get_map_char(
		prog->config.map.grid,
		(t_point){x, y}, prog->config.map.width, prog->config.map.height);
	if (cell == CELL_SPACE)
		return ;
	if (cell == CELL_WALL)
		color = minimap->wall;
	else if (cell == CELL_EMPTY)
		color = minimap->floor;
	pos.x = (x * MINIMAP_SCALE) - minimap->offset.x + MINIMAP_MARGIN;
	pos.y = (y * MINIMAP_SCALE) - minimap->offset.y + MINIMAP_MARGIN;
	if (cell == CELL_WALL)
		draw_square_in_circle(prog, MINIMAP_SCALE - 1, pos, color);
	else
		draw_square_in_circle(prog, MINIMAP_SCALE, pos, color);
}

static void	draw_minimap_cells(\
	t_program *prog, t_point start, t_point end, t_minimap *minimap)
{
	t_point	current;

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
			draw_map_cell_circular(prog, minimap, current.x, current.y);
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
	minimap->offset.x = \
		(prog->player.pos_x * MINIMAP_SCALE) - (MINIMAP_SIZE / 2);
	minimap->offset.y = \
		(prog->player.pos_y * MINIMAP_SCALE) - (MINIMAP_SIZE / 2);
	start.x = (int)prog->player.pos_x - (minimap->radius / MINIMAP_SCALE) - 2;
	start.y = (int)prog->player.pos_y - (minimap->radius / MINIMAP_SCALE) - 2;
	end.x = (int)prog->player.pos_x + (minimap->radius / MINIMAP_SCALE) + 2;
	end.y = (int)prog->player.pos_y + (minimap->radius / MINIMAP_SCALE) + 2;
	draw_circle(&prog->screen_img, minimap->center, minimap->radius, minimap->space);
	draw_minimap_cells(prog, start, end, minimap);
	draw_player_indicator(prog, minimap);
	draw_circle_gradient(&prog->screen_img, &prog->minimap);
	return (SUCCESS);
}
