/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/22 16:54:28 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// // on cree un tableau double h
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen

// look : l'angle vers lequel on regarde
t_heights	*calcul(t_2d player, char **map, int mapx, int mapy, double look, double inv_distance, t_heights *h)
{
	int		x;
	double	tangle;

	x = 0;
	h[0].angle = -M_PI / 4;
	while (x < WINDOWX)
	{
		ray_casting(&h, h[x].angle + look, map, player, mapx, mapy, x);
		h[x].h = h[x].h / cos(h[x].angle);
		tangle = tan(h[x].angle);
		x++;
		h[x].angle = atan(tangle + inv_distance);
	}
	return (h);
}
