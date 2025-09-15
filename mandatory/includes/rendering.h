/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 19:02:34 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/15 22:52:40 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDERING_H
# define RENDERING_H

# include "types.h"

/* === EVENT HANDLING FUNCTIONS === */
int				on_window_close(t_program *prog);
int				on_key_press(int keycode, t_program *prog);
int				on_key_release(int keycode, t_program *prog);
int				on_game_update(t_program *prog);

/* === INITIALIZATION FUNCTIONS === */
int				init_mlx_staff(t_program *prog);
void			init_program(t_program *prog, char *av);

/* === DRAWING FUNCTIONS === */
int				draw_background(t_config *config, t_image *img);
void			put_pixel(t_image *img, int x, int y, unsigned int color);
unsigned int	get_pixel(t_image *img, int x, int y);

/* === COLOR FUNCTIONS === */
unsigned int	create_argb(t_color color);

#endif /* RENDERING_H */
