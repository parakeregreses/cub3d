/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coord_to_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:59:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/07 15:02:43 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_2d	coord_to_map(t_2d coord)
{
	t_2d	map_coord;

	map_coord.x = coord.x / wall_height;
	map_coord.y = coord.y / wall_height;
	return (map_coord);
}
