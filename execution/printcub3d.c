/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printcub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:30:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:00:09 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

mlx_texture_t	*choice(double angle, t_texture *textures, int dir)
{
	if (cos(angle) > 0)
	{
		if (dir == HORIZONTAL)
			return (textures->w);
		if (sin(angle) > 0)
			return (textures->n);
		return (textures->s);
	}
	if (dir == HORIZONTAL)
		return (textures->e);
	if (sin(angle) > 0)
		return (textures->n);
	return (textures->s);
}

int	texture_x(int direction, t_heights h, double angle, double texture_width)
{
	int	x;

	if (direction == VERTICAL)
	{
		x = (double)((int)h.y % (wall_size));
		if (sin(h.angle + ft_rad(angle)) < 0)
			x = wall_size - x;
		x = texture_width * x / (wall_size);
	}
	else
	{
		x = (double)((int)h.x % (wall_size));
		if (cos(h.angle + ft_rad(angle)) > 0)
			x = wall_size - x;
		x = texture_width * x / (wall_size);
	}
	if ((int) x < 0)
		x = 0;
	if (x > texture_width)
		x = texture_width;
	return (x);
}

// the texture pixels are 0 <= pixel < texture.width/texture.height
void	printcub3d(void *param1)
{
	int				i;
	t_param			*param;
	t_2d			text_pos;

	text_pos.y = 0;
	param = (t_param *) param1;
	i = 0;
	param->h = calcul(param, ft_rad(param->player.angle), param->h);
	while (i < WINDOWX)
	{
		param->texture = choice(param->h[i].angle + ft_rad(param->player.angle),
				param->textures, param->h[i].direction);
		text_pos.x = texture_x(param->h[i].direction, param->h[i],
				param->player.angle, param->texture->width);
		draw_x(i, param->h[i].h, param, text_pos);
		i++;
	}
}
