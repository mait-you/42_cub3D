/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_bonus.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 12:35:06 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 01:42:30 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_BONUS_H
# define RAYCASTING_BONUS_H

# include "types_bonus.h"

/* === INITIALIZATION FUNCTIONS === */
int			init_player(t_program *prog);

/* === RAYCASTING CORE FUNCTIONS === */
void		render_raycasting(t_program *prog);
void		init_ray(t_program *prog, int x);
void		set_steps_sidedist(t_program *prog, t_ray *ray);
void		perform_dda(t_program *prog);
void		calculate_wall_height(t_program *prog);
void		calculate_wall_hit(t_program *prog);

/* === DDA ALGORITHM FUNCTIONS === */
void		step_to_next_grid_line(t_ray *ray);
bool		check_wall_collision(t_program *prog, t_ray *ray);
bool		ray_hits_door(t_program *prog, t_ray *ray);

/* === TEXTURE FUNCTIONS === */
t_texture	choose_wall_texture(t_program *prog);
bool		handle_door_rendering(t_program *prog, t_texture *texture, \
		int *door_index);
void		init_texture_coords(t_program *prog, t_texture *texture);
void		correct_door_tex(t_program *prog, t_texture *texture, \
		int is_door, int door_index);

/* === RENDERING FUNCTIONS === */
void		draw_texture_column(t_program *prog, t_texture texture, \
		int screen_x);
void		render_wall(t_program *prog, int screen_x);

/* === PLAYER MOVEMENT FUNCTIONS === */
void		camera_rotation(t_program *prog, int keycode);
void		handle_player_movement(t_program *prog);
int			check_corner_collision(t_program *prog, double nx, double ny);

/* === DOOR FUNCTIONS === */
void		update_doors(t_program *prog);
int			find_door_pos(t_program *prog, int x, int y);

/* === UTILITY FUNCTIONS === */
double		get_curr_time(void);
double		acce_then_dece(double t);

#endif /* RAYCASTING_BONUS_H */
