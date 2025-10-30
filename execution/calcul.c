/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:22:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 07:28:05 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// // on cree un tableau double h
// // h[0][xscreen] = angle pour lequel xscreen
// // h[1][xscreen] = hauteur percue du mur en xscreen

// look : l'angle vers lequel on regarde
t_heights	*calcul(t_param *param, double look, t_heights *h)
{
	int		x;
	double	tangle;

	x = 0;
	h[0].angle = -M_PI / 4;
	while (x < WINDOWX)
	{
		ray_casting(&h, h[x].angle + look, param, x);
		h[x].h = h[x].h / cos(h[x].angle);
		tangle = tan(h[x].angle);
		x++;
		h[x].angle = atan(tangle + param->inv_distance);
	}
	return (h);
}
