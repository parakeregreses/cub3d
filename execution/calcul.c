/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 13:49:56 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	**calcul2(t_2d player, char **map, int mapx, int mapy, double **h, int x);

// // on cree un tableau double qui repertorie toutes les hauteurs en fonction de xscreen, et les angles successifs pour lesquels on calcul xscreen
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen

// double	**calcul(t_2d player, char **map, int mapx, int mapy)
// {
// 	double	**h;
// 	int		x;
// 	double	tangle;
// 	double	screen_distance;

// 	screen_distance = WINDOWX/(2 * tan(ft_rad(OMEGA/2)));
// 	// printf("screendist = %f\n", screen_distance);
// 	h = malloc(sizeof(double **) * 2);
// 	h[0] = malloc(sizeof(double *) * WINDOWX);
// 	h[1] = malloc(sizeof(double *) * WINDOWX);
// 	x = 0;
// 	h[0][0] = ft_rad(45);
// 	while (x < WINDOWX)
// 	{
// 		printf("angle = %f\n", ft_deg(h[0][x]));
// 		h[1][x] = perceived_height(ray_casting(h[0][x], map, player, mapx, mapy));
// 		// printf("h[1][x] = %f\n", h[1][x]);
// 		tangle = tan(h[0][x]);
// 		x++;
// 		h[0][x] = atan((screen_distance * tangle / (screen_distance - tangle)));
// 		if (h[0][x] < 0)
// 			return (calcul2(player, map, mapx, mapy, h, x));
// 		// printf("tangle = %f, angle = %f\n", tangle, h[0][x]);
// 		// printf("x = %d\n", x);
// 	}
// 	return (h);
// }

double	**calcul(t_2d player, char **map, int mapx, int mapy)
{
	double	**h;
	int		x;
	double	tangle;
	double	screen_distance;

	screen_distance = WINDOWX/(2 * tan(ft_rad(OMEGA/2)));
	// printf("screendist = %f\n", screen_distance);
	h = malloc(sizeof(double **) * 2);
	h[0] = malloc(sizeof(double *) * WINDOWX);
	h[1] = malloc(sizeof(double *) * WINDOWX);
	x = 0;
	h[0][0] = ft_rad(45);
	while (x < WINDOWX)
	{
		printf("angle = %f\n", ft_deg(h[0][x]));
		h[1][x] = perceived_height(ray_casting(h[0][x], map, player, mapx, mapy));
		// printf("h[1][x] = %f\n", h[1][x]);
		tangle = tan(h[0][x]);
		x++;
		h[0][x] = atan(tangle - (1 / screen_distance));
		if (h[0][x] < 0)
			return (calcul2(player, map, mapx, mapy, h, x));
		// printf("tangle = %f, angle = %f\n", tangle, h[0][x]);
		// printf("x = %d\n", x);
	}
	return (h);
}
// pour la deuxieme partie de l'ecran
double	**calcul2(t_2d player, char **map, int mapx, int mapy, double **h, int x)
{
	double	tangle;
	double	screen_distance;

	printf("change !\n");
	screen_distance = WINDOWX/(2 * tan(ft_rad(OMEGA/2)));
	// printf("screendist = %f\n", screen_distance);
	h[0][x] = ft_rad(0);
	while (x < WINDOWX)
	{
		printf("angle = %f\n", ft_deg(h[0][x]));
		h[1][x] = perceived_height(ray_casting(h[0][x], map, player, mapx, mapy));
		tangle = tan(h[0][x]);
		x++;
		h[0][x] = atan(tangle + (1 / screen_distance));
		// printf("tangle = %f, angle = %f\n", tangle, h[0][x]);
		// printf("x = %d\n", x);
	}
	return (h);
}
