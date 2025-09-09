/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting_bonus.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 12:35:06 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/09 15:27:44 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_CASTING_BONUS_H
# define RAY_CASTING_BONUS_H

/* === TYPE DEFINITIONS === */
typedef struct s_program		t_program;
typedef struct s_raycasting		t_ray;
typedef struct s_texture		t_texture;

/* === FUNCTION DECLARATIONS === */
int			init_player(t_program *prog);
void		render_raycasting(t_program *prog);
void		init_ray(t_program *prog, int x);
void		set_steps_sidedist(t_program *prog, t_ray *ray);
void		perform_dda(t_program *prog);
void		calculate_wall_height(t_program *prog);
void		step_to_next_grid_line(t_ray *ray);
bool		check_wall_collision(t_program *prog, t_ray *ray);
bool		handle_door_collision(t_program *prog, t_ray *ray);
t_texture	choose_wall_texture(t_program *prog);
bool		handle_door_rendering(t_program *prog, t_texture *texture,
				int *door_index);
void		setup_texture_coordinates(t_program *prog, t_texture *texture);
void		draw_texture_column(t_program *prog, t_texture texture,
				int screen_x);
void		correct_texture(t_program *prog, t_texture *texture,
				int is_door, int door_index);
void		camera_rotation(t_program *prog, int keycode);
void		handle_player_movement(t_program *prog);
void		render_door(t_program *prog);
int			find_door_pos(t_program *prog, int x, int y);
double		get_curr_time(void);
double		ease_in_out(double t);
void		calculate_wall_distance(t_program *prog);
void		draw_wall_line(t_program *prog, int screen_x);
int			check_corner_collision(t_program *prog, double nx, double ny);

#endif /* RAY_CASTING_BONUS_H */
