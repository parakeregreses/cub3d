/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/22 17:14:56 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	printcub3d(void *param1)
{
	int			i;
	t_param		*param;
	mlx_texture_t	*texture;
	t_2d		text_pos;
	// int	ratio;

	text_pos.y = 1;
	param = (t_param *) param1;
	i = 0;
	param->h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	// texture = mlx_load_png("./pimpkin.png");
	texture = mlx_load_png("./textures/pimpkin.png");
	if (texture == NULL)
		exit(EXIT_FAILURE);
	while (i < WINDOWX)
	{
		// printf("i = %d, text_pos.x = %f\n", i, text_pos.x);
		// printf("i = %i, x = %f, y = %f\n", i, h[2][i], h[3][i]);
		// if ((param->h[i]).direction == VERTICAL)
		// 	text_pos.x = (int) ((int) param->h[i].y % wall_size) * texture->width / param->h[i].h;
		// else
		// 	text_pos.x = (int)  texture->width * (((int) param->h[i].x % wall_size) / param->h[i].h);
		// while (text_pos.x >= texture->width)
		// {
		// 	text_pos.x = text_pos.x - texture->width;
		// 	// printf("skruik\n");
		// 	// text_pos.x = 1;
		// }
		// ratio = param->h[i].h / (texture->width);
		printf("x = %f\n", param->h[i].x);
		if ((int) param->h[i].y % wall_size == 0)
		{
			printf("yo, i = %d\n", i);
			int y = 0;
			while (y < WINDOWY)
				colorpixel(param->img, i, y++, 0xffff009d);
		}
		// else
		// 	draw_x(i, param->h[i].h, 0xffff009d, param->img, param->mlx, text_pos, texture);
		// text_pos.x++;
		i++;
		// i = i + 100;
		// i = i + texture->width;
		// if (i == ratio)
		// {
		// 	ratio = ratio + ratio;
		// 	text_pos.x++;
		// }
	}
	// printf("\n\n\n");
}