/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 17:29:51 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 10:45:44 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	texture(mlx_t *mlx, int x, int y)
{
	mlx_texture_t	*texture;
	mlx_image_t		*img;

	texture = mlx_load_png("./text/wolftex/pics/mossy.png");
	// if (!texture)
    //     error();
	img = mlx_texture_to_image(mlx, texture);
	// if (!img)
    //     error();
	mlx_image_to_window(mlx, img, x, y);
	return ((int) texture->height);
	// // if (mlx_image_to_window(mlx, img, x, y) < 0)
    // //     // error();
	// 	return ;
}

// int	main(void)
// {
// 	mlx_image_t		*img;
// 	mlx_image_t		*img2;
// 	mlx_t			*mlx;
// 	mlx_texture_t	*texture;
// 	mlx_texture_t	*texture2;
	
// 	mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
// 	texture = mlx_load_png("./text/wolftex/pics/mossy.png");
// 	texture2 = mlx_load_png("./text/wolftex/pics/redbrick.png");
// 	img = mlx_texture_to_image(mlx, texture);
// 	mlx_image_to_window(mlx, img, 0, 0);
// 	img2 = mlx_texture_to_image(mlx, texture2);
// 	mlx_image_to_window(mlx, img2, 1, 1);
// 	mlx_loop(mlx);
// 	mlx_close_window(mlx);
// 	mlx_terminate(mlx);
// }