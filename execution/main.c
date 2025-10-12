/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/12 14:23:18 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static mlx_image_t* img;
static double		angle;


void ft_printcub3d(void *param)
{
	double		**h;
	char		**map;
	t_player	player;
	int			i;
	// mlx_t		*mlx;

	// mlx = param;
	(void) param;

	map = malloc(sizeof(char *) * 5);
	map[0] = ft_strdup("1111111");
	map[1] = ft_strdup("1010001");
	map[2] = ft_strdup("10000N1");
	map[3] = ft_strdup("1111111");
	map[4] = NULL;
	player.position = map_to_coord(2, 5, 0);
	player.look.x = 1;
	player.look.y = 0;
	i = 0;
	// while (angle < 180)
	// {
		h = calcul(player.position, map, 4, 7, ft_rad(angle));
		i = 0;
		while (i < WINDOWX)
		{
			draw_x(i, h[1][i], 0xffff009d, img);
			i++;
		}
		angle = angle + 1;
		usleep(1000);
	// }
	// free_tab((void **) map);
}

int	main(void)
{
	mlx_t*		mlx;
	// mlx_image_t	*img;

	mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (mlx == NULL)
	{
		printf("Error\nmlx = NULL\n");
		exit(EXIT_FAILURE);
	}
	img = mlx_new_image(mlx, WINDOWX, WINDOWY);
	if (img == NULL)
	{
		mlx_close_window(mlx);
		printf("Error\nimg = NULL\n");
		exit(EXIT_FAILURE);
	}
	if (mlx_image_to_window(mlx, img, 0, 0) == -1)
	{
		mlx_close_window(mlx);
		printf("Error\ndisplay image\n");
		exit(EXIT_FAILURE);
	}

	//
	mlx_loop_hook(mlx, ft_printcub3d, mlx);
	mlx_loop_hook(mlx, ft_hook, mlx);

	//
	mlx_loop(mlx);
	mlx_terminate(mlx);
}
