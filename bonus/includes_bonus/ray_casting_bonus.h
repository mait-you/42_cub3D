/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting_bonus.h                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 12:35:06 by muidbell          #+#    #+#             */
/*   Updated: 2025/08/31 18:38:40 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAY_CASTING_BONUS_H
# define RAY_CASTING_BONUS_H

typedef struct s_program	t_program;
typedef struct s_raycasting	t_ray;

int		init_player(t_program *prog);
void	render_raycasting(t_program *prog);
void	camera_rotation(t_program *prog, int keycode);
void	handle_player_movement(t_program *prog);
void	perform_dda(t_program *prog);
void	init_ray(t_program *prog, int x);
void	set_steps_sidedist(t_program *prog, t_ray *ray);
void	calculate_wall_height(t_program *prog);
void	render_door(t_program *prog);
double	get_curr_time(void);

#endif
