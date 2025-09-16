/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/16 10:39:51 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_BONUS_H
# define TYPES_BONUS_H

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
typedef struct s_door		t_door;
typedef struct s_minimap	t_minimap;
typedef enum e_dir			t_dir;
typedef enum e_cell_type	t_cell_type;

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
	CELL_DOOR = 'D',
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
	t_col				r;
	t_col				g;
	t_col				b;
	t_col				a;
	unsigned int		rgbt;
	bool				init;
};

/**
 * @brief Image structure for MLX image handling
 */
struct s_image
{
	void				*img_ptr;
	char				*addr;
	int					width;
	int					height;
	int					bits_per_pixel;
	int					size_line;
	int					endian;
};

/**
 * @brief Texture structure for wall and sprite textures
 */
struct s_texture
{
	t_image				img;
	char				*texture_path;
	int					texture_column;
	int					tex_y;
	double				tex_row_pos;
	double				tex_row_step;
	int					screen_y;
	unsigned int		color;
};

/**
 * @brief Map structure containing the game grid
 */
struct s_map
{
	char				**grid;
	int					width;
	int					height;
};

/* === GAME STATE STRUCTURES === */
/**
 * @brief Player structure with position and direction vectors
 */
struct s_player
{
	double				pos_x;
	double				pos_y;
	double				dir_x;
	double				dir_y;
	double				plane_x;
	double				plane_y;
};

/**
 * @brief Raycasting structure for DDA algorithm
 */
struct s_raycasting
{
	double				camera_x;
	double				raydir_x;
	double				raydir_y;
	int					map_x;
	int					map_y;
	double				delta_x;
	double				delta_y;
	double				sidedist_x;
	double				sidedist_y;
	double				step_x;
	double				step_y;
	bool				hit;
	bool				hit_door;
	int					hit_side;
	double				perp_wall_dist;
	int					wall_height;
	int					draw_start;
	int					draw_end;
	int					wall_dir;
	double				wall_hit_pos;
};

/**
 * @brief Key state structure for input handling
 */
struct s_keys
{
	bool				w;
	bool				s;
	bool				a;
	bool				d;
	bool				left;
	bool				right;
};

/**
 * @brief Collision detection structure
 */
struct s_collision
{
	double				current_x;
	double				current_y;
	int					cell_x;
	int					cell_y;
	double				move_dir_x;
	double				move_dir_y;
	double				corner_x;
	double				corner_y;
	double				dist_to_corner_x;
	double				dist_to_corner_y;
	double				distance;
};

/**
 * @brief Direction and plane vectors structure
 */
struct s_dir_plane
{
	double				dir_x;
	double				dir_y;
	double				plane_x;
	double				plane_y;
};

/* === BONUS FEATURES STRUCTURES === */
/**
 * @brief Door structure for interactive elements
 */
struct s_door
{
	t_point				door_pos;
	bool				door_state;
	double				door_progress;
	bool				is_ver_hor;
};

/**
 * @brief Minimap rendering structure
 */
struct s_minimap
{
	t_point				offset;
	t_point				center;
	t_point				player_pixel;
	t_image				*ptr_to_screen_img;
	int					radius;
};

/* === MAIN STRUCTURES === */
/**
 * @brief Game configuration structure
 */
struct s_config
{
	char				*file_path;
	int					fd_file_path;
	int					lines_offset;
	t_texture			wall_textures[4];
	t_texture			door_texture;
	t_texture			torch_texture[7];
	t_color				floor_color;
	t_color				ceiling_color;
	t_point				player_pos;
	t_dir				player_dir;
	t_map				map;
};

/**
 * @brief Main program structure containing all game components
 */
struct s_program
{
	void				*mlx_ptr;
	void				*win_ptr;
	t_image				screen_img;
	t_config			config;
	t_player			player;
	t_ray				raycasting;
	t_keys				keys;
	t_collision			collision;
	t_door				*doors;
	t_minimap			minimap;
	int					number_of_doors;
	double				delta_time;
	double				prev_time;
	int					torch_frame;
};

#endif /* TYPES_BONUS_H */
