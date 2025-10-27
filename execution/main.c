/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 21:57:40 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// on cree un tableau de double h
// h[0][xscreen] = angle pour lequel xscreen
// h[1][xscreen] = hauteur percue du mur en xscreen
// h[2][xscreen] = x mur
// h[3][xscreen] = y mur
// h[4][xscreen] = horizontal ou vertical

t_heights	*alloc_h(void)
{
	t_heights	*h;

	h = malloc(sizeof(t_heights) * WINDOWX);
	if (h == NULL)
	{
		write(2, "malloc error\n", 13);
		exit(EXIT_FAILURE);
	}
	return (h);
}

t_data	parsing(void)
{
	t_data	initial_data;

	initial_data.map = malloc(sizeof(char *) * 5);
	initial_data.map[0] = ft_strdup("1111111");
	initial_data.map[1] = ft_strdup("1010001");
	initial_data.map[2] = ft_strdup("10000N1");
	initial_data.map[3] = ft_strdup("1111111");
	initial_data.map[4] = NULL;
	initial_data.north = "./textures/pimpkin.png";
	initial_data.south = "./textures/pimpkin.png";
	initial_data.east = "./textures/pimpkin.png";
	initial_data.west = "./textures/pimpkin.png";
	initial_data.mapx = 4; // test
	initial_data.mapy = 7; // test
	// initial_data.floor = 0xffdabe93;
	// initial_data.ceiling = 0xffabf8a3;
	return (initial_data);
}

int	main(void)
{
	t_data		initial_data;
	t_param		param;
	t_heights	*h;

	initial_data = parsing();
	param.map = initial_data.map;
	param.textures = load_textures(initial_data);
	if (param.textures == NULL)
		return (1);
	param.mapx = initial_data.mapx;
	param.mapy = initial_data.mapy;
	param.ceiling = 0xffdabe93;
	// param.ceiling = *initial_data.ceiling;
	param.floor = 0xffabf8a3;
	// param.floor = *initial_data.floor;
	param.player.angle = 180;
	param.player.position = map_to_coord(2, 5, 0);
	param.inv_distance = (2 * tan(OMEGA / 2)) / WINDOWX;
	h = alloc_h();
	if (h == NULL)
	{
		free(param.textures);
		return (1);
	}
	param.h = h;
	launch_window(param);
	free(h);
	free(param.textures);
	free(initial_data.map); // test
}
