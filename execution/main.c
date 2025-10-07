/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/07 17:07:55 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	front_wall(char **map, t_2d player, mlx_image_t	*img, int clr)
{
	int	i;
	int x;

	(void) img;

	i = 1;
	while (map[(int) player.x - i] && map[(int) player.x - i][(int) player.y] && map[(int) player.x - i][(int) player.y] != '1') // si regarde vers nord : x - i. si vers sud : x + i. si vers est : y + i. si vers ouest : y + i
		printf("i = %d\n", i++);
	printf("c'est parti ! i = %d\n", i);
	x = (WINDOWX - wall_size)/2;
	while (x < WINDOWX/2 + (WINDOWX - wall_size)/2)
		draw_x(x++, wall_size/i, clr, img);
}

int	main(void)
{
	char	**map;
	void		*id;
	mlx_image_t	*img;
	t_2d	player;
	double		**h;

	map = malloc(sizeof(char *) * 6);
	map[0] = ft_strdup("1111111111");
	map[1] = ft_strdup("1000000001");
	map[2] = ft_strdup("1111111111");
	map[3] = ft_strdup("1N10000001");
	map[4] = ft_strdup("1111111111");
	map[5] = NULL;

	id = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (id == NULL)
	{
		printf("Error\nid = NULL\n");
		exit(EXIT_FAILURE);
	}
	img = mlx_new_image(id, WINDOWX, WINDOWY);
	mlx_image_to_window(id, img, 0, 0);
	player = map_to_coord(1, 3, 0);
	printf("player.x = %f, player.y = %f\n", player.x, player.y);
	h = calcul(player, map, 10 * wall_size, 5 * wall_size);
	printf("ok\n");
	int i = 0;
	while (i < WINDOWX)
	{
		// printf("attention la team, i = %d, h[i] = %f\n", i, h[1][i]);
		draw_x(i, h[1][i], 0xffff009d, img);
		i++;
	}
	mlx_loop_hook(id, ft_hook, id);
	mlx_loop(id);
	mlx_terminate(id);
	free_tab((void **) map);
}
