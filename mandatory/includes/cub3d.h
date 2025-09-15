/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/15 17:34:07 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

/* === SYSTEM INCLUDES === */
# include <mlx.h>
# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

/* === PROJECT INCLUDES === */
# include "../../libft/include/get_next_line.h"
# include "../../libft/include/libft.h"
# include "parsing.h"
# include "ray_casting.h"
# include "render.h"

/* === TYPE DEFINITIONS === */
typedef struct s_program		t_program;
typedef struct s_config			t_config;
typedef struct s_color			t_color;
typedef struct s_point			t_point;
typedef struct s_texture		t_texture;
typedef struct s_image			t_image;
typedef struct s_map			t_map;
typedef struct s_player			t_player;
typedef struct s_raycasting		t_ray;
typedef struct s_keys			t_keys;
typedef struct s_collision		t_collision;
typedef struct s_dir_plane		t_dir_plane;
typedef enum e_dir				t_dir;
typedef enum e_cell_type		t_cell_type;
typedef enum e_colors			t_colors;
typedef unsigned char			t_col;

/* === PROGRAM CONSTANTS === */
/*  */
# define CUB3D_PROMPT			"\e[1;36mcub3D\e[1;31m : Error\e[0m\n"

/* Return codes */
# define SUCCESS				0
# define FAILURE				1

/* Window configuration */
# define TITLE					"cub3D"
# define WIN_WIDTH				1280
# define WIN_HEIGHT				720

/* Game constants */
# define DIR_COUNT				4
# define VERTICAL				0
# define HORIZONTAL				1
# define WALK_SPEED				0.04
# define ROTATION_SPEED			0.05
# define PLAYER_RADIUS			0.01

/* Player initialization constants */
# define PLAYER_POS_OFFSET		0.5
# define FOV_PLANE_DIST			0.66

/* Direction vectors */
# define DIR_NORTH_X			0.0
# define DIR_NORTH_Y			-1.0
# define DIR_SOUTH_X			0.0
# define DIR_SOUTH_Y			1.0
# define DIR_EAST_X				1.0
# define DIR_EAST_Y				0.0
# define DIR_WEST_X				-1.0
# define DIR_WEST_Y				0.0

/* Plane vectors */
# define PLANE_NORTH_X			FOV_PLANE_DIST
# define PLANE_NORTH_Y			0.0
# define PLANE_SOUTH_X			-FOV_PLANE_DIST
# define PLANE_SOUTH_Y			0.0
# define PLANE_EAST_X			0.0
# define PLANE_EAST_Y			FOV_PLANE_DIST
# define PLANE_WEST_X			0.0
# define PLANE_WEST_Y			-FOV_PLANE_DIST

/* Raycasting constants */
# define STEP_LEFT				-1
# define STEP_RIGHT				1
# define STEP_UP				-1
# define STEP_DOWN				1
# define HIT_WALL				'1'

/* Key mappings */
# define KEY_W					13
# define KEY_A					0
# define KEY_S					1
# define KEY_D					2
# define KEY_LEFT				123
# define KEY_RIGHT				124
# define KEY_ESC				53

/* === ENUMERATIONS === */
/**
 * @brief Predefined colors
 */
enum e_colors
{
	NO_COLOR = -1,
	BORDER_1_COLOR = 0xFFFFFF,
	BORDER_2_COLOR = 0x9F9F9F,
	BORDER_3_COLOR = 0x4F4F4F,
	VOID_COLOR = 0x00000000,
	WALL_COLOR = 0x00303030,
	DOOR_COLOR = 0x0068462B,
	PLAYER_BORDER_COLOR = 0x000F0F0F,
	PLAYER_IND_COLOR = 0x00F0F0F0,
	PLAYER_DIR_COLOR = 0x00090909,
};

/**
 * @brief Direction enumeration for texture mapping and player orientation
 */
enum e_dir
{
	NO_DIR = -1,
	NORTH,
	SOUTH,
	WEST,
	EAST,
};

/**
 * @brief Map cell type enumeration
 */
enum e_cell_type
{
	CELL_EMPTY = '0',
	CELL_WALL = '1',
	CELL_SPACE = ' ',
	CELL_PLAYER_N = 'N',
	CELL_PLAYER_S = 'S',
	CELL_PLAYER_E = 'E',
	CELL_PLAYER_W = 'W',
};

/* === STRUCTURE DEFINITIONS === */
/**
 * @brief Point structure for 2D coordinates
 */
struct s_point
{
	int		x;
	int		y;
};

/**
 * @brief Color structure with RGBT components
 */
struct s_color
{
	t_col			r;
	t_col			g;
	t_col			b;
	t_col			a;		/* alpha/transparency */
	unsigned int	rgbt;	/* 0xTTRRGGBB */
	bool			init;
};

/**
 * @brief Image structure for MLX image handling
 */
struct s_image
{
	void	*img_ptr;
	char	*addr;
	int		width;
	int		height;
	int		bits_per_pixel;
	int		size_line;
	int		endian;
};

/**
 * @brief Texture structure for wall and sprite textures
 */
struct s_texture
{
	t_image			img;
	char			*texture_path;
	int				texture_column;
	int				tex_y;
	double			tex_row_pos;
	double			tex_row_step;
	int				y;
	unsigned int	color;
};

/**
 * @brief Map structure containing the game grid
 */
struct s_map
{
	char	**grid;
	int		width;
	int		height;
};

/**
 * @brief Player structure with position and direction vectors
 */
struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
};

/**
 * @brief Raycasting structure for DDA algorithm
 */
struct s_raycasting
{
	double	camera_x;
	double	raydir_x;
	double	raydir_y;
	int		map_x;
	int		map_y;
	double	delta_x;
	double	delta_y;
	double	sidedist_x;
	double	sidedist_y;
	double	step_x;
	double	step_y;
	bool	hit;
	int		hit_side;
	double	perp_wall_dist;
	int		wall_height;
	int		draw_start;
	int		draw_end;
	int		wall_dir;
	double	wall_hit_pos;
};

/**
 * @brief Key state structure for input handling
 */
struct s_keys
{
	bool	w;
	bool	s;
	bool	a;
	bool	d;
	bool	left;
	bool	right;
};

/**
 * @brief Collision detection structure
 */
struct s_collision
{
	int		cell_x;
	int		cell_y;
	double	corner_x;
	double	corner_y;
	double	diff_x;
	double	diff_y;
	double	dx;
	double	dy;
	double	dist;
};

/**
 * @brief Direction and plane vectors structure
 */
struct s_dir_plane
{
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
};

/**
 * @brief Game configuration structure
 */
struct s_config
{
	char		*file_path;
	int			fd_file_path;
	int			lines_offset;
	t_texture	wall_textures[DIR_COUNT];
	t_color		floor_color;
	t_color		ceiling_color;
	t_point		player_pos;
	t_dir		player_dir;
	t_map		map;
};

/**
 * @brief Main program structure containing all game components
 */
struct s_program
{
	void		*mlx_ptr;
	void		*win_ptr;
	t_image		screen_img;
	t_config	config;
	t_player	player;
	t_ray		raycasting;
	t_keys		keys;
	t_collision	collision;
	double		delta_time;
	double		prev_time;
};

#endif /* CUB3D */
