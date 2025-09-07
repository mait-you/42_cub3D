/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 15:13:00 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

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

int				init_mlx_staff(t_program *prog);
void			init_program(t_program *prog);

int				draw_background(t_config *config, t_image *img);
void			put_pixel(t_image *img, int x, int y, unsigned int color);
unsigned int	get_pixel(t_image *img, int x, int y);

unsigned int	create_rgb(t_program *prog, t_color color);
t_color			create_color(unsigned int rgb);

#endif /* RENDER_H */
