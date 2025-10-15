/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 17:48:43 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	printcub3d(void *param1)
{
	double		**h;
	int			i;
	t_param		*param;
	mlx_texture_t	*texture;
	t_2d		text_pos;
	int	ratio;

	text_pos.y = 1;
	param = (t_param *) param1;
	i = 0;
	h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	// texture = mlx_load_png("./pimpkin.png");
	texture = mlx_load_png("./textures/pimpkin.png");
	if (texture == NULL)
		exit(EXIT_FAILURE);
	while (i < WINDOWX)
	{
		// printf("i = %i, x = %f, y = %f\n", i, h[2][i], h[3][i]);
		if (h[4][i] == VERTICAL)
			text_pos.x = (int) ((int) h[3][i] % wall_size) * texture->width / h[1][i];
		else
			text_pos.x = (int)  texture->width * (((int) h[2][i] % wall_size) / h[1][i]);
		if (text_pos.x >= texture->width)
			text_pos.x = 1;
		ratio = h[1][i] / (texture->width);
		draw_x(i, h[1][i], 0xffff009d, param->img, param->mlx, text_pos, texture);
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
}