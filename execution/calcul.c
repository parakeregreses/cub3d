/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 11:46:00 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// // on cree un tableau double h
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen

// look : l'angle vers lequel on regarde
double	**calcul(t_2d player, char **map, int mapx, int mapy, double look, double inv_distance, double **h)
{
	int		x;
	double	tangle;

	x = 0;
	h[0][0] = -M_PI / 4;
	while (x < WINDOWX)
	{
		h[1][x] = height(ray_casting(h[0][x] + look, map, player, mapx, mapy));
		h[1][x] = h[1][x] / cos(h[0][x]);
		tangle = tan(h[0][x]);
		x++;
		h[0][x] = atan(tangle + inv_distance);
	}
	return (h);
}
