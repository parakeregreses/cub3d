/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_distance.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:51:14 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 12:03:27 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	wall_distance(t_2d player, t_2d wall)
{
	printf("wall.y = %f, diffy = %f, au carre : %f\n", wall.y, (wall.y - player.y), pow((wall.y - player.y), 2));
	return (sqrt(pow((player.x - wall.x), 2) + pow((wall.y - player.y), 2)));
	// return ((wall.y - player.y));
}
