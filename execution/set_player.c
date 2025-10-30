/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_player.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:28:29 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:31:26 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

void	set_orientation(t_player *player, char player_char)
{
	if (player_char == 'N')
		player->angle = 90;
	else if (player_char == 'S')
		player->angle = 270;
	else if (player_char == 'E')
		player->angle = 180;
	else if (player_char == 'W')
		player->angle = 0;
}

void	set_player(char **map, t_player *player)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (map[x])
	{
		y = 0;
		while (map[x][y])
		{
			if (is_player_char(map[x][y]))
			{
				ft_printf("Found player at: %d, %d\n", x, y);
				player->position = map_to_coord(x, y, 0);
				set_orientation(player, map[x][y]);
				map[x][y] = '0';
			}
			y++;
		}
		x++;
	}
}
