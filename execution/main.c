/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 16:38:19 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(void)
{
	char	**map;
	t_2d	player;
	double	**h;

	map = malloc(sizeof(char *) * 5);
	map[0] = ft_strdup("1111111");
	map[1] = ft_strdup("1010001");
	map[2] = ft_strdup("10000N1");
	map[3] = ft_strdup("1111111");
	map[4] = NULL;
	player = map_to_coord(2, 5, 0);
	h = calcul(player, map, 4 * (wall_size), 7 * (wall_size));
	print_cub3d(h);
	free_tab((void **) map);
}
