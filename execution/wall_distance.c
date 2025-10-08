/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_distance.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:51:14 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 15:49:03 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// knowing the player xy position and the wall wy position,
// returns the distance of the wall (using pythagore)
double	wall_distance(t_2d player, t_2d wall)
{
	printf("dist = %f\n\n", sqrt(pow((player.x - wall.x), 2) + pow((wall.y - player.y), 2)));
	return (sqrt(pow((player.x - wall.x), 2) + pow((wall.y - player.y), 2)));
}
