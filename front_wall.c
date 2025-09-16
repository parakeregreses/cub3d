/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   front_wall.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:04:46 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/16 14:12:54 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// on part du principe que le joueur regarde vers le nord

// int	front_wall(char **map, t_2d player)
// {
// 	int	i;
// 	int x;

// 	i = 1;
// 	while (map[player.x + i][player.y] != 1) // si regarde vers nord : x - i. si vers sud : x + i. si vers est : y + i. si vers ouest : y + i
// 		i++;
// 	x = (WINDOWX - wall_height)/2;
// 	while (x < WINDOWX/2 + (WINDOWX - wall_height)/2)
// 		draw_wall_x(x, wall_height/i, 0xffcabe93, img);
// }