/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul_img.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:50:52 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 10:54:55 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// // on cree un tableau double qui repertorie toutes les hauteurs en fonction de xscreen, et les angles successifs pour lesquels on calcul xscreen
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen
// // h = malloc(sizeof(int *) * WINDOWX);

double	**test(t_2d player, int wall_ortho_distance)
{
	double	**h;
	t_2d wall;

	wall.x = 1;
	wall.y = 4;
	h = malloc(sizeof(double **) * 2);
	h[0] = malloc(sizeof(double *) * WINDOWX);
	h[1] = malloc(sizeof(double *) * WINDOWX);
	h = fill_tab(h, 0, player, wall, VERTICAL, wall_ortho_distance);
	return (h);
}

// // voici une fonction qui doit continuer a remplir le tableau pour un mur situe dans la map
// // // tangle = tangente de l'ange alpha
// // int	fill_tab(double ***h, int xscreen, t_2d wall, t_2d player, int direction, int wall_ortho_distance)
// // {
// // 	int		i;
// // 	double	wally0;
// // 	double	tangle;

// // 	i = 0;
// // 	player = map_to_coord(player.x, player.y);
// // 	wall = map_to_coord(wall.x, wall.y);
// // 	wally0 = wall.y;
// // 	while (i < (wall_size))
// // 	while (wall.y >= (wally0 - (wall_size)) && (i < WINDOWX - xscreen))
// // 	{
// // 		printf("wall.y = %f\n", wall.y);
// // 		if (xscreen + i - 1 < 0)
// // 			tangle = ft_rad(45);
// // 		else
// // 			tangle = tan(*(h[0][xscreen + i - 1]));
// // 		printf("%f, %f\n", *(h[0][xscreen + i]), *(h[0][xscreen + i]));
// // 		*(h[0][xscreen + i]) = atan((screen_distance * tangle / (screen_distance - tangle)));
// // 		*(h[1][xscreen + i]) = perceived_height(wall_distance(player, wall));
// // 		if (direction == HORIZONTAL)
// // 			wall.x = wall.x + 1;
// // 		if (direction == VERTICAL)
// // 			wall.y = wall.y + (tangle - tan(*(h[0][xscreen + i]))) * wall_ortho_distance;
// // 		printf("i = %d, wall.y = %f, variation = %f\n", i, wall.y, (tangle - tan(*(h[0][xscreen + i]))) * wall_ortho_distance);
// // 		// printf("tangle = %f, tan2 = %f, walldist = %d\n", tangle, tan(h[0][xscreen + i]), wall_ortho_distance);
// // 		i++;
// // 	}
// // 	return (i);
// // }

// tangle = tangente de l'ange alpha
double	**fill_tab(double **h, int xscreen, t_2d wall, t_2d player, int direction, int wall_ortho_distance)
{
	int		i;
	double	wally0;
	double	tangle;

	int screen_distance = 100;
	i = 0;
	player = map_to_coord(player.x, player.y, 0);
	wall = map_to_coord(wall.x, wall.y, 0);
	wally0 = wall.y;
	// while (i < (wall_size))
	while (wall.y >= (wally0 - (wall_size)) && (i < WINDOWX - xscreen))
	{
		printf("wall.y = %f\n", wall.y);
		if (xscreen + i - 1 < 0)
			tangle = tan(ft_rad(45));
		else
			tangle = tan(h[0][xscreen + i - 1]);
		// printf("%f, %f\n", h[0][xscreen + i], h[0][xscreen + i]);
		h[0][xscreen + i] = atan((screen_distance * tangle / (screen_distance - tangle)));
		h[1][xscreen + i] = perceived_height(wall_distance(player, wall));
		if (direction == HORIZONTAL)
			wall.x = wall.x + 1;
		if (direction == VERTICAL)
			wall.y = wall.y + (tangle - tan(h[0][xscreen + i])) * wall_ortho_distance;
		// printf("i = %d, wall.y = %f, variation = %f\n", i, wall.y, (tangle - tan(h[0][xscreen + i])) * wall_ortho_distance);
		// printf("tangle = %f, tan2 = %f, walldist = %d\n", tangle, tan(h[0][xscreen + i]), wall_ortho_distance);
		i++;
	}
	printf("ok\n");
	return (h);
}

