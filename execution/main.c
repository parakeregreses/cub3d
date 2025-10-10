/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/10 17:40:08 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(void)
{
	char		**map;
	t_player	player;
	double		**h;

	map = malloc(sizeof(char *) * 5);
	map[0] = ft_strdup("1111111");
	map[1] = ft_strdup("1010001");
	map[2] = ft_strdup("10000N1");
	map[3] = ft_strdup("1111111");
	map[4] = NULL;
	player.position = map_to_coord(2, 5, 0);
	player.look.x = 0;
	player.look.y = 1;
	printf("beta = %f\n", ft_deg(asin(player.look.y)));
	h = calcul(player.position, map, 4 * (wall_size), 7 * (wall_size), asin(player.look.y) + ft_rad(90));
	print_cub3d(h);
	free_tab((void **) map);
}
