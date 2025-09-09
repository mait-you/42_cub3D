CC					= cc
CFLAGS				= -Wall -Wextra -Werror #-fsanitize=address -g
LDFLAGS 			= -lmlx -lXext -lX11 -lm

NAME				= cub3D
BONUS				= cub3D_bonus
LIBFT				= libft/libft.a
MLXDIR				= minilibx/
MLX					= $(MLXDIR)libmlx.a

OBJ_DIR				= obj/
LIBFT_OBJDIR		= $(OBJ_DIR)libft/

INC_DIR				= mandatory/includes/
BONUS_INC_DIR		= bonus/includes_bonus/
LIBFT_INC_DIR		= libft/include/
MLX_INC_DIR			= $(MLXDIR)

RED					= \033[0;31m
GREEN				= \033[0;32m
YELLOW				= \033[0;33m
BLUE				= \033[0;34m
PURPLE				= \033[0;35m
CYAN				= \033[0;36m
WHITE				= \033[0;37m
BOLD				= \033[1m
RESET				= \033[0m

HEADERS				= $(INC_DIR)cub3d.h $(INC_DIR)parsing.h $(INC_DIR)ray_casting.h \
					$(INC_DIR)render.h
BONUS_HEADERS		= $(BONUS_INC_DIR)cub3d_bonus.h $(BONUS_INC_DIR)parsing_bonus.h $(BONUS_INC_DIR)ray_casting_bonus.h \
					$(BONUS_INC_DIR)render_bonus.h
LIBFT_HEADERS		= $(LIBFT_INC_DIR)ft_allocate.h $(LIBFT_INC_DIR)get_next_line.h \
					$(LIBFT_INC_DIR)libft.h

LIBFT_SRCS = \
	libft/allocate/ft_allocate.c \
	libft/allocate/ft_allocate_action.c \
	libft/allocate/ft_allocate_utils.c \
	libft/string_manipulation/ft_strlen.c \
	libft/string_manipulation/ft_strlcpy.c \
	libft/string_manipulation/ft_strlcat.c \
	libft/string_manipulation/ft_strchr.c \
	libft/string_manipulation/ft_strrchr.c \
	libft/string_manipulation/ft_strcspn.c \
	libft/string_manipulation/ft_strncmp.c \
	libft/string_manipulation/ft_strnstr.c \
	libft/string_manipulation/ft_strdup.c \
	libft/string_transformations/ft_toupper.c \
	libft/string_transformations/ft_tolower.c \
	libft/string_transformations/ft_strtrim.c \
	libft/string_transformations/ft_substr.c \
	libft/string_transformations/ft_strjoin.c \
	libft/string_transformations/ft_itoa.c \
	libft/string_transformations/ft_strmapi.c \
	libft/string_transformations/ft_striteri.c \
	libft/string_transformations/ft_atoi.c \
	libft/string_transformations/ft_split.c \
	libft/memory_management/ft_memset.c \
	libft/memory_management/ft_memcpy.c \
	libft/memory_management/ft_memmove.c \
	libft/memory_management/ft_bzero.c \
	libft/memory_management/ft_memchr.c \
	libft/memory_management/ft_memcmp.c \
	libft/memory_management/ft_calloc.c \
	libft/character_checks/ft_isalpha.c \
	libft/character_checks/ft_isdigit.c \
	libft/character_checks/ft_isalnum.c \
	libft/character_checks/ft_isascii.c \
	libft/character_checks/ft_isprint.c \
	libft/output_functions/ft_putchar_fd.c \
	libft/output_functions/ft_putstr_fd.c \
	libft/output_functions/ft_putendl_fd.c \
	libft/output_functions/ft_putnbr_fd.c \
	libft/get_next_line/get_next_line.c \
	libft/get_next_line/get_next_line_utils.c

SRCS = \
	mandatory/srcs/main.c \
	mandatory/srcs/cleanup/error_msg.c \
	mandatory/srcs/cleanup/error_cleanup.c \
	mandatory/srcs/hook/on_game_update.c \
	mandatory/srcs/hook/on_key_press.c \
	mandatory/srcs/hook/on_key_release.c \
	mandatory/srcs/hook/on_window_close.c \
	mandatory/srcs/init/init.c \
	mandatory/srcs/init/init_player.c \
	mandatory/srcs/parsing/parsing.c \
	mandatory/srcs/parsing/texture_parser.c \
	mandatory/srcs/parsing/color_parser.c \
	mandatory/srcs/parsing/map_parser.c \
	mandatory/srcs/parsing/config_validator.c \
	mandatory/srcs/parsing/config_parser.c \
	mandatory/srcs/raycasting/raycast.c \
	mandatory/srcs/raycasting/dda_algo.c \
	mandatory/srcs/render/render_background.c \
	mandatory/srcs/utils/parsing_utils.c \
	mandatory/srcs/utils/render_utils.c \
	mandatory/srcs/utils/ray_utils.c

BONUS_SRCS = \
	bonus/srcs_bonus/main_bonus.c \
	bonus/srcs_bonus/cleanup_bonus/error_msg_bonus.c \
	bonus/srcs_bonus/cleanup_bonus/error_cleanup_bonus.c \
	bonus/srcs_bonus/hook_bonus/on_game_update_bonus.c \
	bonus/srcs_bonus/hook_bonus/on_key_press_bonus.c \
	bonus/srcs_bonus/hook_bonus/on_key_release_bonus.c \
	bonus/srcs_bonus/hook_bonus/on_window_close_bonus.c \
	bonus/srcs_bonus/hook_bonus/on_mouse_move_bonus.c \
	bonus/srcs_bonus/init_bonus/init_bonus.c \
	bonus/srcs_bonus/init_bonus/init_raycasting.c \
	bonus/srcs_bonus/utils_bonus/parsing_utils_bonus.c \
	bonus/srcs_bonus/utils_bonus/render_utils_bonus.c \
	bonus/srcs_bonus/utils_bonus/render_circle_utils_bonus.c \
	bonus/srcs_bonus/utils_bonus/ray_utils.c \
	bonus/srcs_bonus/utils_bonus/cast_ray_utils.c \
	bonus/srcs_bonus/utils_bonus/texture_utils.c \
	bonus/srcs_bonus/parsing_bonus/parsing_bonus.c \
	bonus/srcs_bonus/parsing_bonus/texture_parser_bonus.c \
	bonus/srcs_bonus/parsing_bonus/color_parser_bonus.c \
	bonus/srcs_bonus/parsing_bonus/map_parser_bonus.c \
	bonus/srcs_bonus/parsing_bonus/config_validator_bonus.c \
	bonus/srcs_bonus/parsing_bonus/config_parser_bonus.c \
	bonus/srcs_bonus/render_bonus/render_background_bonus.c \
	bonus/srcs_bonus/render_bonus/render_minimap_bonus.c \
	bonus/srcs_bonus/raycasting_bonus/raycast_bonus.c \
	bonus/srcs_bonus/raycasting_bonus/dda_algo_bonus.c \
	bonus/srcs_bonus/raycasting_bonus/door_animation.c

LIBFT_OBJS = $(LIBFT_SRCS:%.c=$(OBJ_DIR)%.o)
OBJS = $(SRCS:%.c=$(OBJ_DIR)%.o)
BONUS_OBJS = $(BONUS_SRCS:%.c=$(OBJ_DIR)%.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -L$(MLXDIR) -L./libft -lft -lmlx -lXext -lX11 -lm -o $(NAME)
	printf "\n$(GREEN)$(BOLD)Successfully built $(CYAN)$(NAME)$(RESET)\n"

bonus: $(BONUS)

$(BONUS): $(LIBFT) $(MLX) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -L$(MLXDIR) -L./libft -lft -lmlx -lXext -lX11 -lm -o $(BONUS)
	printf "\n$(GREEN)$(BOLD)Successfully built $(CYAN)$(BONUS)$(RESET)\n"

$(LIBFT): $(LIBFT_OBJS)
	ar rcs $(LIBFT) $(LIBFT_OBJS)
	printf "\n$(GREEN)$(BOLD)Successfully created $(CYAN)$(LIBFT)$(RESET)\n"

$(MLX):
	$(MAKE) -C $(MLXDIR) &> /dev/null
	printf "$(GREEN)MLX library built successfully$(RESET)\n"

$(OBJ_DIR)libft/%.o: libft/%.c $(LIBFT_HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(LIBFT_INC_DIR) -c $< -o $@
	printf "$(CYAN)[libft]$(RESET) Compiling: $(YELLOW)$<$(RESET)           \r"

$(OBJ_DIR)mandatory/%.o: mandatory/%.c $(HEADERS) $(LIBFT_HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(INC_DIR) -I$(LIBFT_INC_DIR) -I$(MLX_INC_DIR) -c $< -o $@
	printf "$(CYAN)[srcs]$(RESET) Compiling: $(YELLOW)$<$(RESET)           \r"

$(OBJ_DIR)bonus/%.o: bonus/%.c $(BONUS_HEADERS) $(LIBFT_HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I$(BONUS_INC_DIR) -I$(LIBFT_INC_DIR) -I$(MLX_INC_DIR) -c $< -o $@
	printf "$(CYAN)[bonus]$(RESET) Compiling: $(YELLOW)$<$(RESET)           \r"

clean:
	$(MAKE) -C $(MLXDIR) clean &> /dev/null
	rm -rf $(OBJ_DIR)
	printf "$(RED)Cleaned object files$(RESET)\n"

fclean: clean
	$(MAKE) -C $(MLXDIR) clean &> /dev/null
	rm -f $(NAME)
	rm -f $(BONUS)
	rm -f $(LIBFT)
	printf "$(RED)Cleaned object and binary $(CYAN)$(NAME)$(RESET), $(CYAN)$(BONUS)$(RESET) and $(CYAN)$(LIBFT)$(RESET)\n"

re: fclean all

.NOTPARALLEL: re
.PHONY: all bonus clean fclean re mlx_clean
.SILENT: