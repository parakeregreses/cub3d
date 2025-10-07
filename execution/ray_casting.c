/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/07 17:08:30 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// renvoie la distance du mur pour un angle donne
double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d ray;
	t_2d map_coord;

	ray.y = player.y - wall_size/2;
	ray.x = player.x - wall_size/(2 * tan(angle));
	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
	{
		map_coord = coord_to_map(ray);
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
		{
			// printf("1 trouve pour %d, %d : wall distance = %f\n", (int) map_coord.x, (int) map_coord.y, wall_distance(player, ray));
			return (wall_distance(player, ray));
		}
		ray.y = ray.y - wall_size;
		ray.x = ray.x - wall_size/tan(angle); // le signe changera selon le cote
	}
	// printf("error wall distance = %f\n", wall_distance(player, ray));
	return (wall_distance(player, ray));
}
