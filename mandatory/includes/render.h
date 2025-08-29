/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/29 19:03:49 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

typedef struct s_program		t_program;
typedef struct s_config			t_config;
typedef struct s_image			t_image;
typedef struct s_point			t_point;

int		on_window_close(t_program *prog);
int		on_key_press(int keycode, t_program *prog);
int		on_key_release(int keycode, t_program *prog);
int		on_game_update(t_program *prog);
int		init_mlx_staff(t_program *prog);
int		draw_background(t_program *prog, t_config *config, t_image *img);
void	put_pixel(t_image *img, int x, int y, unsigned int color);
void	print_config(t_program *prog);

#endif /* RENDER_H */
