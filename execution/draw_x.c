/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 13:15:08 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// draw the wall on the x coordinate of the screen,
// with the height of the wall known


void	texture(mlx_t *mlx, int x, int y)
{
	mlx_texture_t	*texture;
	mlx_image_t		*img;

	texture = mlx_load_png("./text/wolftex/pics/mossy.png");
	// if (!texture)
    //     error();
	img = mlx_texture_to_image(mlx, texture);
	// if (!img)
    //     error();
	if (mlx_image_to_window(mlx, img, x, y) < 0)
        // error();
		return ;
}
		
void	draw_x(int x, int height, int clr, mlx_image_t *img, mlx_t *mlx)
{
	int	y;

	(void) clr;

	y = 0;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			colorpixel(img, x, y, 0xffdabe93);
			y++;
		}
		while (y < ((WINDOWY - height) / 2) + height)
		{
			texture(mlx, x, y);
			// printf("y = %d\n", y);
			// colorpixel(img, x, y, clr);
			y++;
		}
		while (y < WINDOWY)
		{
			colorpixel(img, x, y, 0xffabf8a3);
			y++;
		}
	}
}
