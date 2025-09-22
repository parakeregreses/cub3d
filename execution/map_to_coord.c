/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_to_coord.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:32:58 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 10:36:03 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// convert map position into coordinate,
// considering than a wall length is equal to its height

t_2d	map_to_coord(int x, int y)
{
	t_2d	coord;

	coord.x = x * wall_height;
	coord.y = y * wall_height;
	return (coord);
}
