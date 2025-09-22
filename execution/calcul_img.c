/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calcul_img.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:50:52 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 16:19:37 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// on cree un tableau qui repertorie toutes les hauteurs en fonction de xscreen
// h[xscreen] = hauteur percue du mur en xscreen
// h = malloc(sizeof(int *) * WINDOWX);

double	*test(t_2d player)
{
	double	*h;
	t_2d wall;

	wall.x = 1;
	wall.y = 4;
	h = malloc(sizeof(double *) * WINDOWX);
	h = fill_tab(h, 0, player, wall, VERTICAL);
	return (h);
}

// voici une fonction qui doit continuer a remplir le tableau pour un mur situe dans la map
double	*fill_tab(double *h, int xscreen, t_2d wall, t_2d player, int direction)
{
	int		i;
	double	wally0;

	i = 0;
	player = map_to_coord(player.x, player.y);
	wall = map_to_coord(wall.x, wall.y);
	wally0 = wall.y;
	// while (i < wall_height)
	while (wall.y > wally0 - wall_height)
	{
		h[xscreen + i] = perceived_height(wall_distance(player, wall));
		if (direction == HORIZONTAL)
			wall.x = wall.x + 1;
		if (direction == VERTICAL)
			wall.y = wall.y - 1;
		i++;
	}
	return (h);
}
