/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   constants_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 07:47:46 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONSTANTS_BONUS_H
# define CONSTANTS_BONUS_H

/* === PROGRAM CONSTANTS === */
# define CUB3D_PROMPT			"\e[1;36mcub3D\e[1;31m : Error\e[0m\n"
# define TITLE					"cub3D"

/* === RETURN CODES === */
# define SUCCESS				0
# define FAILURE				1

/* === WINDOW CONFIGURATION === */
# define WIN_WIDTH				1280
# define WIN_HEIGHT				720

/* === GAME CONSTANTS === */
# define DIR_COUNT				4
# define VERTICAL				0
# define HORIZONTAL				1
# define WALK_SPEED				0.04
# define ROTATION_SPEED			0.05
# define PLAYER_RADIUS			0.01
# define TORCH_FRAME			7

/* === PLAYER INITIALIZATION CONSTANTS === */
# define PLAYER_POS_OFFSET		0.5
# define FOV_PLANE_DIST			0.66

/* === DIRECTION VECTORS === */
# define DIR_NORTH_X			0.0
# define DIR_NORTH_Y			-1.0
# define DIR_SOUTH_X			0.0
# define DIR_SOUTH_Y			1.0
# define DIR_EAST_X				1.0
# define DIR_EAST_Y				0.0
# define DIR_WEST_X				-1.0
# define DIR_WEST_Y				0.0

/* === PLANE VECTORS === */
# define PLANE_NORTH_X			FOV_PLANE_DIST
# define PLANE_NORTH_Y			0.0
# define PLANE_SOUTH_X			-FOV_PLANE_DIST
# define PLANE_SOUTH_Y			0.0
# define PLANE_EAST_X			0.0
# define PLANE_EAST_Y			FOV_PLANE_DIST
# define PLANE_WEST_X			0.0
# define PLANE_WEST_Y			-FOV_PLANE_DIST

/* === DOOR ANIMATION CONSTANTS === */
# define DOOR_OPEN_DISTANCE		2.0
# define DOOR_ANIMATION_SPEED	2.5
# define DOOR_PROGRESS_MIN		0.0
# define DOOR_PROGRESS_MAX		1.0

/* === RAYCASTING CONSTANTS === */
# define STEP_LEFT				-1
# define STEP_RIGHT				1
# define STEP_UP				-1
# define STEP_DOWN				1
# define HIT_WALL				'1'
# define HIT_DOOR				'D'

/* === KEY MAPPINGS === */
# define KEY_W					13
# define KEY_A					0
# define KEY_S					1
# define KEY_D					2
# define KEY_LEFT				123
# define KEY_RIGHT				124
# define KEY_ESC				53

/* === MINIMAP CONFIGURATION === */
# define MINIMAP_MARGIN			17
# define MINIMAP_SCALE			17
# define MINIMAP_SIZE			187
# define PLAYER_SIZE			4
# define BORDER_SIZE			3

/* === PREDEFINED COLORS === */
# define BORDER_1_COLOR			0xFFFFFF
# define BORDER_2_COLOR			0x9F9F9F
# define BORDER_3_COLOR			0x4F4F4F
# define VOID_COLOR				0x00000000
# define WALL_COLOR				0x00303030
# define DOOR_COLOR				0x0068462B
# define PLAYER_BORDER_COLOR	0x000F0F0F
# define PLAYER_IND_COLOR		0x00F0F0F0
# define PLAYER_DIR_COLOR		0x00090909
# define NO_COLOR				-1

# define PIXEL_SIZE				4
# define MOUSE_SENSITIVITY		0.002

#endif /* CONSTANTS_BONUS_H */
