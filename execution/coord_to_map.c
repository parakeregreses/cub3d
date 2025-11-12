/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coord_to_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:59:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/11/12 09:51:10 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_2d	coord_to_map(t_2d coord)
{
	t_2d	map_coord;

	map_coord.x = (int)coord.x / (int)(WALL_SIZE);
	map_coord.y = (int)coord.y / (int)(WALL_SIZE);
	return (map_coord);
}

t_2d	coord_to_map2(double x, double y)
{
	t_2d	map_coord;

	map_coord.x = (int) x / (int)(WALL_SIZE);
	map_coord.y = (int) y / (int)(WALL_SIZE);
	return (map_coord);
}
