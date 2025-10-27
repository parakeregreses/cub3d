/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 12:30:50 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known

// if the image is way bigger than our wall, the programm is really low
		
void	draw_x(int x, double height, int clr, mlx_image_t *img, mlx_t *mlx, t_2d text_pos, mlx_texture_t *texture)
{
	int	y;
	int	y0;
	double	ratio;
	double	ratio0;
	(void) mlx;
	(void) clr;

	y = 0;
	ratio = (double) height / (texture->height);
	ratio0 = ratio;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			colorpixel(img, x, y, 0xffdabe93);
			y++;
		}
		y0 = y;
		if (height >= WINDOWY)
		{
			y0 = - (height - WINDOWY) / 2;
			text_pos.y = - y0 / ratio;
		}
		while (y < ((WINDOWY - height) / 2) + height)
		{
			if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWY && text_pos.x >= 0 && text_pos.x < texture->width && text_pos.y >= 0 && text_pos.y < texture->height)
				((unsigned int *) img->pixels)[(int)x + (int)y * (int)WINDOWX] = ((unsigned int *) texture->pixels)[(int)text_pos.x + (int)text_pos.y * (int)texture->width];
			y++;
			text_pos.y = (y - y0) / ratio;
			if (text_pos.y >= texture->height || (int) text_pos.y < 0)
				text_pos.y = text_pos.y - texture->height;
		}
		while (y < WINDOWY)
		{
			colorpixel(img, x, y, 0xffabf8a3);
			y++;
		}
	}
}
