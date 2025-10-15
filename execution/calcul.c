/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/15 07:45:52 by quclaque         ###   ########.fr       */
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
		ray_casting(&h, h[0][x] + look, map, player, mapx, mapy, x);
		h[1][x] = h[1][x] / cos(h[0][x]);
		tangle = tan(h[0][x]);
		x++;
		h[0][x] = atan(tangle + inv_distance);
	}
	return (h);
}
