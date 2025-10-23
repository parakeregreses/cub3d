/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/23 13:44:46 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	printcub3d(void *param1)
{
	int			i;
	t_param		*param;
	mlx_texture_t	*texture;
	t_2d		text_pos;
	

	text_pos.y = 1;
	param = (t_param *) param1;
	i = 0;
	param->h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	texture = mlx_load_png("./textures/pimpkin.png");
	if (texture == NULL)
		exit(EXIT_FAILURE);
	while (i < WINDOWX)
	{
		if ((param->h[i]).direction == VERTICAL)
			text_pos.x = (int) texture->width * ((double)((int)param->h[i].y % (wall_size)) / (wall_size)) ;
		else
			text_pos.x = (int) texture->width * ((double)((int)param->h[i].x % (wall_size)) / (wall_size)) ;// / param->h[i].h);
		// if (text_pos.x >= texture->width)
		// 	text_pos.x = 1;
		draw_x(i, param->h[i].h, 0xffff009d, param->img, param->mlx, text_pos, texture);
		i++;
	}
}