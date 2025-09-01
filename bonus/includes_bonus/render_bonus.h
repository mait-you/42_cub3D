/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/01 15:51:38 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_BONUS_H
# define RENDER_BONUS_H

typedef struct s_program		t_program;
typedef struct s_config			t_config;
typedef struct s_image			t_image;
typedef struct s_point			t_point;

int		on_window_close(t_program *prog);
int		on_key_press(int keycode, t_program *prog);
int		on_key_release(int keycode, t_program *prog);
int		on_game_update(t_program *prog);
int		on_mouse_move(int x, int y, t_program *prog);
int		on_mouse_enter(t_program *prog);
int		on_mouse_leave(t_program *prog);

int		init_mlx_staff(t_program *prog);
int		draw_background(t_config *config, t_image *img);
void	put_pixel(t_image *img, int x, int y, unsigned int color);
int		render_minimap(t_program *prog);
void	draw_square(t_image *img, t_point pos, unsigned int color, int size);
void	draw_border(t_image *img, unsigned int color, int thickness);
void	clear_image(\
	t_image *img, unsigned int color, t_point start, t_point end);
void	draw_circle(\
	t_image *img, t_point cx_cy, int radius, unsigned int color);
int		is_point_in_circle(t_point x_y, t_point center_x_y, int radius);
void	draw_circle_border(\
	t_image *img, t_minimap *minimap, int size, unsigned int color);
void	draw_circle_gradient(t_program *prog, t_image *img, t_minimap *minimap);
int		init_program(t_program *prog);

unsigned int	create_rgb(t_program *prog, t_color color);

#endif /* RENDER_H */
