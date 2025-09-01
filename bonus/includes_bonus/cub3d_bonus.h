/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: muidbell <muidbell@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 16:02:26 by muidbell          #+#    #+#             */
/*   Updated: 2025/09/01 00:08:55 by muidbell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <mlx.h>
# include <sys/time.h>
# include <stdbool.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>

typedef struct s_program	t_program;
typedef struct s_config		t_config;
typedef struct s_color		t_color;
typedef enum e_dir			t_dir;
typedef struct s_point		t_point;
typedef enum e_err_code		t_err_code;
typedef enum e_cell_type	t_cell_type;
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

# include "../../libft/include/get_next_line.h"
# include "../../libft/include/libft.h"
# include "parsing_bonus.h"
# include "ray_casting_bonus.h"
# include "render_bonus.h"

# undef SUCCESS
# define SUCCESS 0
# undef FAILURE
# define FAILURE 1

# undef TITLE
# define TITLE "cub3D"
# undef WIN_WIDTH
# define WIN_WIDTH 1280
# undef WIN_HEIGHT
# define WIN_HEIGHT 720
# undef DIR_COUNT
# define DIR_COUNT 4
# undef VERTICAL
# define VERTICAL 0
# undef HORIZONTAL
# define HORIZONTAL 1
# undef WALK_SPEED
# define WALK_SPEED 0.05
# undef ROTATION_SPEED
# define ROTATION_SPEED 0.05
# undef PLAYER_RADIUS
# define PLAYER_RADIUS 0.01

# undef KEY_W
# define KEY_W 119
# undef KEY_A
# define KEY_A 97
# undef KEY_S
# define KEY_S 115
# undef KEY_D
# define KEY_D 100
# undef KEY_LEFT
# define KEY_LEFT 65361
# undef KEY_RIGHT
# define KEY_RIGHT 65363
# undef KEY_ESC
# define KEY_ESC 65307

# define MINIMAP_MARGIN 17
# undef MINIMAP_SCALE
# define MINIMAP_SCALE 17
# undef MINIMAP_SIZE
# define MINIMAP_SIZE (MINIMAP_SCALE * 11)
# undef PLAYER_SIZE
# define PLAYER_SIZE 3
# undef MOVE_STEP
# define MOVE_STEP WALK_SPEED * 2
# undef BORDER_SIZE
# define BORDER_SIZE 3

enum				e_dir
{
	NO_DIR = -1,
	NORTH,
	SOUTH,
	WEST,
	EAST,
};

enum				e_cell_type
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

struct				s_point
{
	int				x;
	int				y;
};

struct				s_map
{
	char			**grid;
	int				width;
	int				height;
};

struct				s_color
{
	int				r;
	int				g;
	int				b;
	// int				t;
	unsigned int	rgb;
};

struct				s_image
{
	void			*img_ptr;
	char			*addr;
	int				width;
	int				height;
	int				bits_per_pixel;
	int				size_line;
	int				endian;
	bool			init;
};

struct				s_texture
{
	t_image			img;
	char			*path;
	int				tex_x;
	int				tex_y;
	int				offset;
	double			tex_pos;
	double			tex_step;
	int				y;
	unsigned int	color;
};

struct				s_config
{
	t_texture		textures[DIR_COUNT];
	t_texture		door_texture;
	t_color			floor_color;
	t_color			ceiling_color;
	t_point			player_pos;
	t_dir			player_dir;
	t_map			map;
};

struct				s_player
{
	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;
	double			plane_x;
	double			plane_y;
};

struct				s_raycasting
{
	double			camera_x;
	double			raydir_x;
	double			raydir_y;
	int				map_x;
	int				map_y;
	double			delta_x;
	double			delta_y;
	double			sidedist_x;
	double			sidedist_y;
	double			step_x;
	double			step_y;
	bool			hit;
	bool			hit_door;
	int				side;
	double			perp_wall_dist;
	int				line_height;
	int				draw_start;
	int				draw_end;
	int				wall_dir;
	double			wall_x;
};

struct				s_keys
{
	bool			w;
	bool			s;
	bool			a;
	bool			d;
	bool			left;
	bool			right;
};

struct				s_collision
{
	int				cell_x;
	int				cell_y;
	double			corner_x;
	double			corner_y;
	double			diff_x;
	double			diff_y;
	double			dx;
	double			dy;
	double			dist;
};

struct				s_dir_plane
{
	double			dir_x;
	double			dir_y;
	double			plane_x;
	double			plane_y;
};

struct				s_door
{
	t_point			door_pos;
	bool			door_state;
	double			door_progress;
	bool			is_ver_hor;
};

struct s_minimap
{
	t_point				offset;
	t_point				center;
	int					radius;
	unsigned int		wall;
	unsigned int		floor;
	unsigned int		space;
	unsigned int		border;
	unsigned int		player;
};

struct				s_program
{
	void			*mlx_ptr;
	void			*win_ptr;
	t_image			screen_img;
	char			*file_path;
	t_config		config;
	t_player		player;
	t_ray			raycasting;
	t_keys			keys;
	t_collision		collision;
	int				number_of_doors;
	double			delta_time;
	double			prev_time;
	t_door			*doors;
	int				number_of_dors;
	t_minimap		minimap;
};

#endif /* CUB3D_H */
