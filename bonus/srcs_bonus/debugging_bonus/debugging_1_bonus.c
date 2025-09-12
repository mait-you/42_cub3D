/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debugging_1_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 12:12:03 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/11 15:14:49 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes_bonus/cub3d_bonus.h"

static void	print_texture(\
	const t_texture *texture, char *texture_name, int texture_num)
{
	int	i;

	if (!texture)
	{
		printf("\e[31m❌ Error: %s is NULL\e[0m\n", texture_name);
		return ;
	}
	printf("\e[1;36m📁 %s:\e[0m\n", texture_name);
	i = 0;
	while (i < texture_num)
	{
		printf("  \e[33m[%d]\e[0m ", i);
		if (texture[i].path)
			printf("\e[32m✓\e[0m path='%s' ", texture[i].path);
		else
			printf("\e[31m✗\e[0m path=NULL ");
		printf("📏 %dx%d ", texture[i].img.width, texture[i].img.height);
		if (texture[i].img.load)
			printf("\e[32m✓ loaded\e[0m\n");
		else
			printf("\e[31m✗ not loaded\e[0m\n");
		i++;
	}
}

void	texture_debugging_info(t_program *prog)
{
	const t_config	*config = &prog->config;

	printf("\e[1;33m--- TEXTERS INFO ---\e[0m\n");
	printf("Screen Img img_ptr[%p]\n", prog->screen_img.img_ptr);
	printf("Screen Img addr[%p]\n", prog->screen_img.addr);
	printf("Screen Img width[%d]\n", prog->screen_img.width);
	printf("Screen Img height[%d]\n", prog->screen_img.height);
	printf("Screen Img endian[%d]\n", prog->screen_img.endian);
	printf("Screen Img size_line[%d]\n", prog->screen_img.size_line);
	printf("Screen Img bits_per_pixel[%d]\n", prog->screen_img.bits_per_pixel);
	print_texture(config->wall_textures, "Wall Textures", DIR_COUNT);
	print_texture(&config->door_texture, "Door Texture", 1);
	print_texture(config->torch_texture, "Torch Textures", TORCH_FRAME);
}

static void	print_color(const t_color *color, char *color_name)
{
	if (!color)
	{
		printf("\e[31m❌ Error: %s is NULL\e[0m\n", color_name);
		return ;
	}
	printf("  \e[1;35m🎨 %-7s:\e[0m ", color_name);
	if (color->init)
	{
		printf("\e[31mR=%d\e[0m \e[32mG=%d\e[0m \e[34mB=%d\e[0m \
\e[36m0x%08X\e[0m ", color->r, color->g, color->b, color->rgbt);
		printf("\e[32m✓ loaded\e[0m\n");
	}
	else
	{
		printf("\e[31mR=%d\e[0m \e[32mG=%d\e[0m \e[34mB=%d\e[0m \
\e[36m0x%08X\e[0m ", color->r, color->g, color->b, color->rgbt);
		printf("\e[31m✗ not loaded\e[0m\n");
	}
}

void	color_debugging_info(t_program *prog)
{
	const t_config	*config = &prog->config;

	printf("\e[1;33m--- COLORS INFO ---\e[0m\n");
	print_color(&config->floor_color, "Floor");
	print_color(&config->ceiling_color, "Ceiling");
}
