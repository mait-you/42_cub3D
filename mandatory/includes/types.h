/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/15 11:19:51 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>

/* === TYPE ALIASES === */
typedef unsigned char		t_col;
typedef struct s_program	t_program;
typedef struct s_config		t_config;
typedef struct s_color		t_color;
typedef struct s_point		t_point;
typedef struct s_texture	t_texture;
typedef struct s_image		t_image;
typedef struct s_map		t_map;
typedef struct s_player		t_player;
typedef struct s_raycasting	t_ray;
typedef struct s_keys		t_keys;
typedef struct s_collision	t_collision;
typedef struct s_dir_plane	t_dir_plane;
typedef enum e_dir		t_dir;
typedef enum e_cell_type	t_cell_type;
typedef enum e_colors		t_colors;

/* === ENUMERATIONS === */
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

/**
 * @brief Predefined color enumeration
 */
enum e_colors
{
	NO_COLOR = -1,
};

/* === BASIC STRUCTURES === */
/**
 * @brief Point structure for 2D coordinates
 */
struct s_point
{
	int	x;
	int	y;
};

/**
 * @brief Color structure with RGBT components
 */
struct s_color
{
	t_col		r;
	t_col		g;
	t_col		b;
	t_col		a;
	unsigned int	rgbt;
	bool		init;
};

/**
 * @brief Image structure for MLX image handling
 */
struct s_image
{
	void	*img_ptr;
	char	*addr;
	int	width;
	int	height;
	int	bits_per_pixel;
	int	size_line;
	int	endian;
};

/**
 * @brief Texture structure for wall and sprite textures
 */
struct s_texture
{
	t_image		img;
	char		*texture_path;
	int		tex_x;
	int		tex_y;
	double		tex_pos;
	double		tex_step;
	int		y;
	unsigned int	color;
};

/**
 * @brief Map structure containing the game grid
 */
struct s_map
{
	char	**grid;
	int	width;
	int	height;
};

/* === GAME STATE STRUCTURES === */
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
	int	map_x;
	int	map_y;
	double	delta_x;
	double	delta_y;
	double	sidedist_x;
	double	sidedist_y;
	double	step_x;
	double	step_y;
	bool	hit;
	int	side;
	double	perp_wall_dist;
	int	line_height;
	int	draw_start;
	int	draw_end;
	int	wall_dir;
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
	int	cell_x;
	int	cell_y;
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

/* === MAIN STRUCTURES === */
/**
 * @brief Game configuration structure
 */
struct s_config
{
	char		*file_path;
	int		fd_file_path;
	int		lines_offset;
	t_texture	wall_textures[4];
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

#endif /* TYPES_H */
