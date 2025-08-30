/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/30 10:26:02 by muidbell         ###   ########.fr       */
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
int		init_mlx_staff(t_program *prog);
int		draw_background(t_program *prog, t_config *config, t_image *img);
void	put_pixel(t_image *img, int x, int y, unsigned int color);

#endif /* RENDER_H */
