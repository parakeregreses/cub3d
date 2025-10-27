/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 22:19:27 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known

int	is_in_scope(int x, int y, t_2d text, mlx_texture_t *texture)
{
	if (x > 0 && x < WINDOWX)
	{
		if (y > 0 && y < WINDOWY)
		{
			if (text.x >= 0 && text.x < texture->width)
			{
				if (text.y >= 0 && text.y < texture->height)
					return (TRUE);
			}
		}
	}
	return (FALSE);
}

void	image_pixel_is_texture_pixel(int x, int y, t_2d text, t_param *param)
{
	unsigned int	*img_pixel;
	unsigned int	*text_pixel;

	img_pixel = (unsigned int *) param->img->pixels;
	text_pixel = (unsigned int *) param->texture->pixels;
	img_pixel[x + y * WINDOWX]
		= text_pixel[(int)text.x + (int)text.y * (int)param->texture->width];
}

int	find_y0(double height, int y)
{
	if (height <= WINDOWY)
		return (y);
	return (-(int)(height - WINDOWY) / 2);
}

// if the image is way bigger than our wall, the programm is really low	
void	draw_x(int x, double height, t_param *param, t_2d text_pos)
{
	int			y;
	int			y0;
	double		ratio;
	double		ratio0;

	y = 0;
	ratio = (double) height / (param->texture->height);
	ratio0 = ratio;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
			colorpixel(param->img, x, y++, param->ceiling);
		y0 = find_y0(height, y);
		if (y0 != y)
			text_pos.y = -y0 / ratio;
		while (y < ((WINDOWY - height) / 2) + height)
		{
			if (is_in_scope(x, y, text_pos, param->texture))
				image_pixel_is_texture_pixel(x, y, text_pos, param);
			text_pos.y = (++y - y0) / ratio;
		}
		while (y < WINDOWY)
			colorpixel(param->img, x, y++, param->floor);
	}
}
