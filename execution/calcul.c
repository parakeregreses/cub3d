/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 07:32:21 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// // on cree un tableau double h
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen

// look : l'angle vers lequel on regarde
double	**calcul(t_2d player, char **map, int mapx, int mapy, double look)
{
	double	**h;
	int		x;
	double	tangle;
	double	screen_distance;

	screen_distance = WINDOWX / (2 * tan(ft_rad(OMEGA / 2)));
	h = malloc(sizeof(double **) * 2);
	h[0] = malloc(sizeof(double *) * WINDOWX);
	h[1] = malloc(sizeof(double *) * WINDOWX);
	x = 0;
	h[0][0] = ft_rad(-45);
	while (x < WINDOWX)
	{
		h[1][x] = height(ray_casting(h[0][x] + look, map, player, mapx, mapy));
		h[1][x] = h[1][x] / cos(h[0][x]);
		tangle = tan(h[0][x]);
		x++;
		h[0][x] = atan(tangle + (1 / screen_distance));
	}
	return (h);
}
