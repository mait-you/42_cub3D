/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 23:03:35 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERING_BONUS_H
# define RENDERING_BONUS_H

# include "types_bonus.h"

/* === EVENT HANDLING FUNCTIONS === */
int				on_window_close(t_program *prog);
int				on_key_press(int keycode, t_program *prog);
int				on_key_release(int keycode, t_program *prog);
int				on_game_update(t_program *prog);
int				on_mouse_move(int x, int y, t_program *prog);

/* === INITIALIZATION FUNCTIONS === */
void			init_program(t_program *prog, char *av);
int				init_mlx_staff(t_program *prog);

/* === BASIC DRAWING FUNCTIONS === */
int				draw_background(t_config *config, t_image *img);
void			put_pixel(t_image *img, t_point point, unsigned int color);
unsigned int	get_pixel(t_image *img, t_point point);

/* === MINIMAP FUNCTIONS === */
int				render_minimap(t_program *prog);
void			draw_square(t_image *img, t_point pos, unsigned int color, \
	int size);
int				is_point_in_circle(t_point x_y, t_point center_x_y, int radius);
void			draw_circle(t_image *img, t_point cx_cy, int radius, \
	unsigned int color);
void			draw_minimap_circle_border(t_minimap *minimap, int start, \
	int size, unsigned int color);

/* === COLOR FUNCTIONS === */
unsigned int	create_argb(t_color color);
t_color			create_color(unsigned int rgbt);

#endif /* RENDERING_BONUS_H */
