/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 12:35:06 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/15 22:53:26 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# include "types.h"

/* === INITIALIZATION FUNCTIONS === */
int		init_player(t_program *prog);

/* === RAYCASTING CORE FUNCTIONS === */
void	render_raycasting(t_program *prog);
void	init_ray(t_program *prog, int x);
void	set_steps_sidedist(t_program *prog, t_ray *ray);
void	perform_dda(t_program *prog);
void	calculate_wall_height(t_program *prog);

/* === PLAYER MOVEMENT FUNCTIONS === */
void	camera_rotation(t_program *prog, int keycode);
void	handle_player_movement(t_program *prog);

#endif /* RAYCASTING_H */
