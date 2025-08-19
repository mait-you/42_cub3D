/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 14:23:53 by mait-you          #+#    #+#             */
/*   Updated: 2025/08/19 15:06:58 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void print_map_blueprint(t_program *prog)
{
    int i = 0;
    int j = 0;
    int map_width = 0;
    int map_height = 0;

    while (prog->config.map.grid && prog->config.map.grid[map_height])
        map_height++;
    if (map_height > 0)
    {
        while (prog->config.map.grid[0][map_width])
            map_width++;
    }
    printf("         ");
    printf("\n");
    printf("         ");
    for (j = 0; j < map_width; j++)
        printf("\e[90m %03d \e[0m", j);
    printf("\n");
    printf("         ");
    for (j = 0; j < map_width; j++)
        printf("━━━━━");
    printf("\n");

    i = 0;
    while (prog->config.map.grid && prog->config.map.grid[i])
    {
        printf("\e[90m%03d\e[0m┃", i);
        j = 0;
        while (prog->config.map.grid[i][j])
        {
            char cell = prog->config.map.grid[i][j];
            switch(cell)
            {
                case '1':
                    printf("\e[41m[ 1 ]\e[0m");
                    break;
                case '0':
                    printf("\e[44m[ 0 ]\e[0m");
                    break;
                default:
                    printf("  %c  ", cell);
            }
            j++;
        }
        printf("\n");
        i++;
    }
}

void print_config(t_program *prog)
{
	printf("\n\e[1;36mTexture Paths:\e[0m\n");
	printf("\t\e[90mNorth  \e[0m: [%s][%p]\n", prog->config.textures[NORTH].path
		, prog->config.textures[NORTH].img.img_ptr);
	printf("\t\e[90mSouth  \e[0m: [%s][%p]\n", prog->config.textures[SOUTH].path
		, prog->config.textures[SOUTH].img.img_ptr);
	printf("\t\e[90mWest   \e[0m: [%s][%p]\n", prog->config.textures[WEST].path
		, prog->config.textures[WEST].img.img_ptr);
	printf("\t\e[90mEast   \e[0m: [%s][%p]\n", prog->config.textures[EAST].path
		, prog->config.textures[EAST].img.img_ptr);

	printf("\n\e[1;36mColor Settings:\e[0m\n");
	printf(" \t\e[90mFloor   \e[0m: R[\e[31m%3d\e[0m] G[\e[32m%3d\e[0m] B[\e[34m%3d\e[0m]\n",
		prog->config.floor_color.r,
		prog->config.floor_color.g,
		prog->config.floor_color.b);

	printf("\t\e[90mCeiling \e[0m: R[\e[31m%3d\e[0m] G[\e[32m%3d\e[0m] B[\e[34m%3d\e[0m]\n",
		prog->config.ceiling_color.r,
		prog->config.ceiling_color.g,
		prog->config.ceiling_color.b);

	printf("\n\e[1;36mMap Settings:\e[0m\n");
	print_map_blueprint(prog);
	printf("\n\e[1;36mPlayer Settings:\e[0m\n");
	printf("\t\e[90mY\e[0m [%d]\n", prog->config.player_pos.y);
	printf("\t\e[90mX\e[0m [%d]\n", prog->config.player_pos.x);
	printf("\n");
}


