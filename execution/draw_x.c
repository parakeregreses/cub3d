/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 11:08:37 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known
		
void	draw_x(int x, int height, int clr, mlx_image_t *img, mlx_t *mlx, t_2d text_pos, mlx_texture_t *texture)
{
	int	y;
	int	y0;
	double	ratio;
	double	ratio0;
	(void) mlx;
	(void) clr;
	int		i;

	y = 0;
	i = 1;
		ratio = (double) height / (texture->height);
	ratio0 = ratio;
	if (height >= WINDOWY)
		text_pos.y = (height - WINDOWY) / (2 * ratio);
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			colorpixel(img, x, y, 0xffdabe93);
			y++;
		}
		y0 = y;
		while (y < ((WINDOWY - height) / 2) + height)
		{
			// text_pos.x = 2;
			// text_pos.y = 1;
			// if (text_pos.y == 0 && y > 590 && y < 602 && y != 1100 && y != 1101)
			// 	printf("ratio0 = %f, ratio = %f, %d, %f, %f\n", ratio0, ratio, y, text_pos.x, text_pos.y);
			if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWY && text_pos.x >= 0 && text_pos.x < texture->width && text_pos.y >= 0 && text_pos.y < texture->height)
				((unsigned int *) img->pixels)[(int)x + (int)y * (int)WINDOWX] = ((unsigned int *) texture->pixels)[(int)text_pos.x + (int)text_pos.y * (int)texture->width];
			y++;
			while ((int) ratio < i)
			{
				ratio = ratio + ratio0;
				text_pos.y++;
			}
			i++;
			if ((y - y0) == (int) ratio)
			{
				ratio = ratio + ratio0;
				text_pos.y++;
			}
			if (text_pos.y >= texture->height || (int) text_pos.y < 0)
				text_pos.y = 0;
		}
		while (y < WINDOWY)
		{
			colorpixel(img, x, y, 0xffabf8a3);
			y++;
		}
	}
}
