/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/15 11:06:49 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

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
# include "parsing_bonus.h"
# include "ray_casting_bonus.h"
# include "render_bonus.h"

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
typedef struct s_door			t_door;
typedef struct s_minimap		t_minimap;
typedef enum e_dir				t_dir;
typedef enum e_err_code			t_err_code;
typedef enum e_cell_type		t_cell_type;
typedef enum e_colors			t_colors;
typedef unsigned char			t_col;

/* === PROGRAM CONSTANTS === */
/*  */
# define DEBUGGING				0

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
# define TORCH_FRAME			7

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

/* Door animation constants */
# define DOOR_OPEN_DISTANCE		2.0
# define DOOR_ANIMATION_SPEED	2.5
# define DOOR_PROGRESS_MIN		0.0
# define DOOR_PROGRESS_MAX		1.0

/* Raycasting constants */
# define STEP_LEFT				-1
# define STEP_RIGHT				1
# define STEP_UP				-1
# define STEP_DOWN				1
# define HIT_WALL				'1'
# define HIT_DOOR				'D'

/* Key mappings */
# define KEY_W					13
# define KEY_A					0
# define KEY_S					1
# define KEY_D					2
# define KEY_LEFT				123
# define KEY_RIGHT				124
# define KEY_ESC				53

/* Minimap configuration */
# define MINIMAP_MARGIN			17
# define MINIMAP_SCALE			17
# define MINIMAP_SIZE			187		/* MINIMAP_SCALE * 11 */
# define PLAYER_SIZE			4
# define BORDER_SIZE			3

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
	CELL_DOOR = 'D',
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
	int				tex_x;
	int				tex_y;
	double			tex_pos;
	double			tex_step;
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
	bool	hit_door;
	int		side;
	double	perp_wall_dist;
	int		line_height;
	int		draw_start;
	int		draw_end;
	int		wall_dir;
	double	wall_x;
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
	double		current_x;
	double		current_y;
	int			cell_x;
	int			cell_y;
	double		move_dir_x;
	double		move_dir_y;
	double		corner_x;
	double		corner_y;
	double		dist_to_corner_x;
	double		dist_to_corner_y;
	double		distance;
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
 * @brief Door structure for interactive elements
 */
struct s_door
{
	t_point	door_pos;
	bool	door_state;
	double	door_progress;
	bool	is_ver_hor;
};

/**
 * @brief Minimap rendering structure
 */
struct s_minimap
{
	t_point	offset;
	t_point	center;
	t_image	*ptr_to_screen_img;
	int		radius;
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
	t_texture	door_texture;
	t_texture	torch_texture[TORCH_FRAME];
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
	t_door		*doors;
	t_minimap	minimap;
	int			number_of_doors;
	double		delta_time;
	double		prev_time;
	int			torch_frame;
};

#endif /* CUB3D_BONUS_H */
