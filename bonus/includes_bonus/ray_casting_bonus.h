/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting_bonus.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 12:35:06 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/04 08:41:19 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_CASTING_BONUS_H
# define RAY_CASTING_BONUS_H

typedef struct s_program	t_program;
typedef struct s_raycasting	t_ray;
typedef struct s_texture	t_texture;

int		init_player(t_program *prog);
void	render_raycasting(t_program *prog);
void	camera_rotation(t_program *prog, int keycode);
void	handle_player_movement(t_program *prog);
void	perform_dda(t_program *prog);
void	init_ray(t_program *prog, int x);
void	set_steps_sidedist(t_program *prog, t_ray *ray);
void	calculate_wall_height(t_program *prog);
void	render_door(t_program *prog);
void	apply_texture_rotation(\
	t_program *prog, t_texture *texture, int is_door, int door_index);
int		find_door_pos(t_program *prog, int x, int y);
double	get_curr_time(void);
double	ease_in_out(double t);
void	initialize_doors(t_program *prog);

#endif
