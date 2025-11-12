/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_to_coord.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:32:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/11/12 09:51:21 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_2d	map_to_coord_left(int x, int y);
t_2d	map_to_coord_front(int x, int y);
t_2d	map_to_coord_right(int x, int y);

// convert map position into coordinate of beginning point of the wall,
// considering than a wall length is equal to its height

t_2d	map_to_coord(int x, int y, int mode)
{
	t_2d	coord;

	if (mode == LEFT)
		return (map_to_coord_left(x, y));
	if (mode == RIGHT)
		return (map_to_coord_right(x, y));
	if (mode == FRONT)
		return (map_to_coord_front(x, y));
	coord.x = (x + 0.5) * (WALL_SIZE);
	coord.y = (y + 0.5) * (WALL_SIZE);
	return (coord);
}

// coordonate of walls being at the left of the player
t_2d	map_to_coord_left(int x, int y)
{
	t_2d	coord;

	coord.x = (x + 1) * (WALL_SIZE);
	coord.y = (y + 1) * (WALL_SIZE);
	return (coord);
}

// coordonate of walls being at the front (horizontal) of the player
t_2d	map_to_coord_front(int x, int y)
{
	t_2d	coord;

	coord.x = x * (WALL_SIZE);
	coord.y = (y + 1) * (WALL_SIZE);
	return (coord);
}

// coordonate of walls being at the right of the player
t_2d	map_to_coord_right(int x, int y)
{
	t_2d	coord;

	coord.x = x * (WALL_SIZE);
	coord.y = y * (WALL_SIZE);
	return (coord);
}
