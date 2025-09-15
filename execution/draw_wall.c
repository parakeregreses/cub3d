/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 12:03:46 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/15 13:16:37 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_wall_x(int x, int height, int clr, mlx_image_t	*img);

void	ft_colorpixel(mlx_image_t *img, int x, int y, unsigned int clr)
{
	int		i;
	
	// printf("x = %d, y = %d, clr = %d\n", x, y, clr);
	if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWY)
	{
		i = (int)x + (int)y * (int)WINDOWX;
		((unsigned int *) img->pixels)[(int) i] = clr;
	}
}

// void	draw_wall(mlx_image_t	*img)
// {
// 	int	x;
// 	int	y;

// 	x = 0;
// 	while (x < WINDOWX)
// 	{
// 		y = 0;
// 		while (y < WINDOWY)
// 		{
// 			if (y < WINDOWY / 4)
// 				ft_colorpixel(img, x, y, 0xffffff00);
// 			if (y > 3 * WINDOWY / 4)
// 				ft_colorpixel(img, x, y, 0xff0000ff);
// 			// else if (y > WINDOWX / 4)
// 			y++;
// 		}
// 		x++;
// 	}
// }

void	draw_wall(mlx_image_t *img)
{
	int	x;
	int xstop;
	int	*h;
	int	*clr;

	h = malloc(sizeof(int *) * WINDOWX);
	clr = malloc(sizeof(int *) * WINDOWX);
	x = 0;
	h[0] = WINDOWY;
	clr[0] = 0xfffff000;
	while (x < WINDOWX && h[x] > wall_height)
	{
		// draw_wall_x(x, h, 0xffff0000, img);
		x++;
		h[x] = h[x - 1] - 1;
		clr[x] = 0xff4a4558;
	}
	xstop = x;
	while (x < WINDOWX - xstop)
	{
		// draw_wall_x(x, h, 0xffff0000, img);
		x++;
		h[x] = h[x - 1];
		clr[x] = 0xff948bb0;
	}
	while (x < WINDOWX && h[x] < WINDOWY)
	{
		// draw_wall_x(x, h, 0xffff0000, img);
		h[x] = h[x - 1] + 1;
		clr[x] = 0xffb9aedc;
		x++;
	}
	x = 0;
	while (x < WINDOWX)
	{
		draw_wall_x(x, h[x], clr[x], img);
		x++;
	}
}

void	draw_wall_x(int x, int height, int clr, mlx_image_t	*img)
{
	int y;
	y = 0;
	while (y < WINDOWY)
	{
		while (y < (WINDOWY - height) / 2)
		{
			ft_colorpixel(img, x, y, 0xffcabe93);
			y++;
		}
		while (y < ((WINDOWY - height) / 2) + height)
		{
			ft_colorpixel(img, x, y, clr);
			y++;
		}
		while (y < WINDOWY)
		{
			ft_colorpixel(img, x, y, 0xffdbe8d3);
			y++;
		}
	}	
}
