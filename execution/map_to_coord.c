/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_to_coord.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:32:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/06 12:00:49 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// convert map position into coordinate of beginning point of the wall,
// considering than a wall length is equal to its height

t_2d	map_to_coord(int x, int y)
{
	t_2d	coord;

	coord.x = (x + 0.5) * wall_height;
	coord.y = (y + 0.5) * wall_height;
	return (coord);
}
