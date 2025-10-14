/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 11:04:45 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known
		
void	draw_x(int x, int height, int clr, mlx_image_t *img, mlx_t *mlx, int *is_texture)
{
	int	y;
	mlx_texture_t	*texture;
	mlx_image_t		*img2;

	(void) clr;

	y = 0;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			colorpixel(img, x, y, 0xffdabe93);
			y++;
		}
		if (*is_texture == FALSE)
				y = ((WINDOWY - height) / 2) + height;
		while (y < ((WINDOWY - height) / 2) + height)
		{
			texture = mlx_load_png("./text/wolftex/pics/mossy.png");
			img2 = mlx_texture_to_image(mlx, texture);
			mlx_image_to_window(mlx, img2, x, y);
			y = y + texture->height;
			*is_texture = FALSE;
			// printf("y = %d\n", y);
			// colorpixel(img, x, y, clr);
			// y++;
		}
		while (y < WINDOWY)
		{
			colorpixel(img, x, y, 0xffabf8a3);
			y++;
		}
	}
	
	// if (height == 0)
	// 	return (1);
	// return (texture->width);
}
