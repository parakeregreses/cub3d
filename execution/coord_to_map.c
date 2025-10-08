/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coord_to_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:59:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 12:08:36 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_2d	coord_to_map(t_2d coord)
{
	t_2d	map_coord;

	map_coord.x = (double) coord.x / (double) (wall_size);
	map_coord.y = (double) coord.y / (double) (wall_size);
	// printf("%f / %d = %f\n", coord.x, (wall_size), map_coord.x);
	// printf("%f / %d = %f\n\n", coord.y, (wall_size), map_coord.y);
	return (map_coord);
}
