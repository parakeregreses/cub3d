/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 10:31:36 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// the texture pixels are 0 <= pixel < texture.width/texture.height
void	printcub3d(void *param1)
{
	int			i;
	t_param		*param;
	mlx_texture_t	*texture;
	t_2d		text_pos;
	

	text_pos.y = 0;
	param = (t_param *) param1;
	i = 0;
	param->h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	texture = mlx_load_png("./textures/pimpkin.png");
	if (texture == NULL)
		exit(EXIT_FAILURE);
	// text_pos.x = 0;
	// text_pos.y = 1;
	// printf("texture->width = %u, texture->height = %u\n", texture->width, texture->height);
	while (i < WINDOWX)
	{
		if (param->h[i].direction == VERTICAL)
			text_pos.x = (texture->width * ((double)((int)param->h[i].y % (wall_size))) / (wall_size));
		else
			text_pos.x = (texture->width * ((double)((int)param->h[i].x % (wall_size))) / (wall_size));
		if ((int) text_pos.x < 0)
			text_pos.x = 0;
		if	(text_pos.x > texture->width)
		{
			// printf("%f\n", text_pos.x);
			text_pos.x = texture->width;
		}
		draw_x(i, param->h[i].h, 0xffff009d, param->img, param->mlx, text_pos, texture);
		i++;
	}
}