/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 10:40:38 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known
void	draw_x(int x, int height, int clr, mlx_image_t	*img)
{
	int	y;

	y = 0;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			colorpixel(img, x, y, 0xffcabe93);
			y++;
		}
		while (y < ((WINDOWY - height) / 2) + height)
		{
			colorpixel(img, x, y, clr);
			y++;
		}
		while (y < WINDOWY)
		{
			colorpixel(img, x, y, 0xffdbe8d3);
			y++;
		}
	}
}
