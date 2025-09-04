/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 09:15:33 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/04 08:40:02 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_BONUS_H
# define PARSING_BONUS_H

# undef WHITE_SPACES
# define WHITE_SPACES " \t\n\v\f\r"

typedef struct s_program		t_program;
typedef struct s_point			t_point;
typedef struct s_map		t_map;

int		parsing(t_program *prog, int ac, char **av);
int		parse_config_file(t_program *prog);
int		parse_texture_line(t_program *prog, char *line);
int		parse_color_line(t_program *prog, char *line);
int		parse_map_line(t_program *prog, char *line);
int		validate_config(t_program *prog);

int		count_args(char **words);
int		is_emty_line(char *line);
int		skip_spaces(char **str);
void	ft_free_args(char **str);
char	get_map_char(t_map *map, t_point p);
int		get_map_dimensions(t_program *prog, char **map);

int		error_msg(char *msg_type, char *the_error, char *msg);
void	error_cleanup_exit(\
	t_program *prog, char *msg_type, char *the_error, char *msg);
int		is_emty_line(char *line);
void	cleanup_exit(t_program *prog);

#endif /* PARSING_H */
