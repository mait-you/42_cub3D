/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/10 09:27:13 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

/* === TYPE DEFINITIONS === */
typedef struct s_program		t_program;
typedef struct s_config			t_config;
typedef struct s_image			t_image;
typedef struct s_point			t_point;
typedef struct s_minimap		t_minimap;
typedef struct s_color			t_color;

/* === FUNCTION DECLARATIONS === */
int				on_window_close(t_program *prog);
int				on_key_press(int keycode, t_program *prog);
int				on_key_release(int keycode, t_program *prog);
int				on_game_update(t_program *prog);
int				on_mouse_move(int x, int y, t_program *prog);

int				init_mlx_staff(t_program *prog);
void			init_program(t_program *prog);

int				draw_background(t_config *config, t_image *img);
void			put_pixel(t_image *img, int x, int y, unsigned int color);
unsigned int	get_pixel(t_image *img, int x, int y);

int				render_minimap(t_program *prog);
void			draw_square(\
	t_image *img, t_point pos, unsigned int color, int size);
int				is_point_in_circle(t_point x_y, t_point center_x_y, int radius);
void			draw_circle(\
	t_image *img, t_point cx_cy, int radius, unsigned int color);
void			draw_circle_border(\
	t_image *img, t_minimap *minimap, int size, unsigned int color);
void			draw_circle_gradient(\
	t_program *prog, t_image *img, t_minimap *minimap);

unsigned int	create_rgb(t_program *prog, t_color color);
t_color			create_color(unsigned int rgb);

void			print_debugging_info(t_program *prog);
void			texture_debugging_info(t_program *prog);
void			color_debugging_info(t_program *prog);
void			player_debugging_info(t_program *prog);
void			map_debugging_info(t_program *prog);

#endif /* RENDER_BONUS_H */
