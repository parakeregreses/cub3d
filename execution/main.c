/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/12 13:24:54 by jlaine-b         ###   ########.fr       */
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
	player.look.x = 1;
	player.look.y = 0;
	// printf("beta = %f\n", ft_deg(45));
	// h = calcul(player.position, map, 4, 7, ft_rad(190));
	void		*id;
	mlx_image_t	*img;
	int			i;
	double		angle;

	id = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (id == NULL)
	{
		printf("Error\nid = NULL\n");
		exit(EXIT_FAILURE);
	}
	// img = mlx_new_image(id, WINDOWX, WINDOWY);
	// mlx_image_to_window(id, img, 0, 0);
	angle = 0;
	while (angle < 180)
	{
		img = mlx_new_image(id, WINDOWX, WINDOWY);
		mlx_image_to_window(id, img, 0, 0);
		h = calcul(player.position, map, 4, 7, ft_rad(angle));
		i = 0;
		while (i < WINDOWX)
		{
			draw_x(i, h[1][i], 0xffff009d, img);
			i++;
		}
		angle = angle + 10;
		usleep(1000);
	}
	mlx_loop_hook(id, ft_hook, id);
	mlx_loop(id);
	mlx_terminate(id);

	free_tab((void **) map);
}
