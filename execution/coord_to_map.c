/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coord_to_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:59:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 11:13:28 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_2d	coord_to_map(t_2d coord)
{
	t_2d	map_coord;

	map_coord.x = (int)coord.x / (int)(wall_size);
	map_coord.y = (int)coord.y / (int)(wall_size);
	return (map_coord);
}

t_2d	coord_to_map2(double x, double y)
{
	t_2d	map_coord;

	map_coord.x = (int) x / (int)(wall_size);
	map_coord.y = (int) y / (int)(wall_size);
	return (map_coord);
}
