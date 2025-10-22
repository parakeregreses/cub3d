/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_x.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:38:31 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/22 17:11:12 by jlaine-b         ###   ########.fr       */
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

	y = 0;
	text_pos.y = 1;
	ratio = (double) height / (texture->height);
	ratio0 = ratio;
	// printf("ratio = %f, %d\n", ratio, (int) ratio);
	// printf("height = %d, textureheight = %u\n", height, (texture->height));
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
			// printf("y = %d, texture.y = %f\n", y, text_pos.y);
			// colorpixel(img, x, y, clr);
			if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWY && text_pos.x > 1 && text_pos.x < texture->width && text_pos.y > 1 && text_pos.y < texture->height)
				((unsigned int *) img->pixels)[(int)x + (int)y * (int)WINDOWX] = ((unsigned int *) texture->pixels)[(int)text_pos.x + (int)text_pos.y * (int)texture->width];
			y++;
			if ((y - y0) == (int) ratio)
			{
				ratio = ratio + ratio0;
				// printf("ratio = %f, %d\n", ratio, (int) ratio);
				text_pos.y++;
			}
			// text_pos.y++;
			if (text_pos.y == texture->height)
				text_pos.y = 1;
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

// int	main(void)
// {
// 	mlx_image_t *img;
// 	mlx_t		*mlx;
// 	t_2d		image_pos;
// 	mlx_texture_t	*texture;

// 	texture = mlx_load_png("./text/wolftex/pics/purplestone.png");
// 	mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
// 	if (mlx == NULL)
// 	{
// 		printf("Error\nmlx = NULL\n");
// 		exit(EXIT_FAILURE);
// 	}
// 	img = mlx_new_image(mlx, WINDOWX, WINDOWY);
// 	if (img == NULL)
// 	{
// 		mlx_close_window(mlx);
// 		printf("Error\nimg = NULL\n");
// 		exit(EXIT_FAILURE);
// 	}
// 	if (mlx_image_to_window(mlx, img, 0, 0) == -1)
// 	{
// 		mlx_close_window(mlx);
// 		printf("Error\ndisplay image\n");
// 		exit(EXIT_FAILURE);
// 	}
// 	image_pos.x = 1;
// 	image_pos.y = 1;

// 	int x = 0;
// 	while (x < 100)
// 	{
// 		draw_x(x++, 100, 0, img, mlx, image_pos, texture);
// 		image_pos.x++;
// 		if (image_pos.x == texture->width)
// 			image_pos.x = 1;
// 	}
// 	mlx_loop(mlx);
// 	mlx_close_window(mlx);
// 	mlx_terminate(mlx);
// }