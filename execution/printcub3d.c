/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 13:11:51 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

mlx_texture_t	*choose_texture(double angle, t_texture textures, int direction)
{
	// printf("h.angle = %f, cos(angle) = %f\n", h.angle, cos(h.angle));
	if (cos(angle) > 0)
	{
		if (direction == HORIZONTAL)
			return (textures.S);
		if (sin(angle) > 0)
			return (textures.W);
		return (textures.E);
	}
	if (direction == HORIZONTAL)
		return(textures.N);
	if (sin(angle) > 0)
		return (textures.W);
	return (textures.E);
}

// the texture pixels are 0 <= pixel < texture.width/texture.height
void	printcub3d(void *param1)
{
	int			i;
	t_param		*param;
	mlx_texture_t	*texture;
	t_2d		text_pos;
	t_texture	textures;

	textures.N = mlx_load_png("./textures/alien.png");
	textures.W = mlx_load_png("./textures/alien.png");
	textures.E = mlx_load_png("./textures/alien.png");
	textures.S = mlx_load_png("./textures/alien.png");
	text_pos.y = 0;
	param = (t_param *) param1;
	i = 0;
	param->h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	while (i < WINDOWX)
	{
		texture = choose_texture(param->h[i].angle + ft_rad(param->player.angle), textures, param->h[i].direction);
		if (param->h[i].direction == VERTICAL)
		{
			text_pos.x = (double)((int)param->h[i].y % (wall_size));
			if (sin(param->h[i].angle + ft_rad(param->player.angle)) > 0)
				text_pos.x = wall_size - text_pos.x;
			text_pos.x = texture->width * text_pos.x / (wall_size);
		}
		else
		{
			text_pos.x = (double) ((int)param->h[i].x % (wall_size));
			if (cos(param->h[i].angle + ft_rad(param->player.angle)) > 0)
				text_pos.x = wall_size - text_pos.x;
			text_pos.x = texture->width * text_pos.x / (wall_size);
		}
		if ((int) text_pos.x < 0)
			text_pos.x = 0;
		if	(text_pos.x > texture->width)
			text_pos.x = texture->width;
		draw_x(i, param->h[i].h, 0xffff009d, param->img, param->mlx, text_pos, texture);
		i++;
	}
}
