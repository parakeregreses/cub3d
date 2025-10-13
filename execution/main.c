/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 10:22:11 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static mlx_image_t* img;


void ft_printcub3d(void *param1)
{
	double		**h;
	int			i;
	t_param		*param;

	param = (t_param *) param1;
	i = 0;
	h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle));
	i = 0;
	// printf("player pos = %f, %f et angle = %f\n", param->player.position.x, param->player.position.y, param->player.angle);
	while (i < WINDOWX)
	{
		draw_x(i, h[1][i], 0xffff009d, img);
		i++;
	}
}

int	main(void)
{
	t_param		param;

	param.map = malloc(sizeof(char *) * 5);
	param.map[0] = ft_strdup("1111111");
	param.map[1] = ft_strdup("1010001");
	param.map[2] = ft_strdup("10000N1");
	param.map[3] = ft_strdup("1111111");
	param.map[4] = NULL;

	param.player.position = map_to_coord(2, 5, 0);
	param.player.position.x = 2185;
	param.player.position.y = 1762;
	param.player.angle = 64;
	
	param.mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (param.mlx == NULL)
	{
		printf("Error\nmlx = NULL\n");
		exit(EXIT_FAILURE);
	}
	img = mlx_new_image(param.mlx, WINDOWX, WINDOWY);
	if (img == NULL)
	{
		mlx_close_window(param.mlx);
		printf("Error\nimg = NULL\n");
		exit(EXIT_FAILURE);
	}
	if (mlx_image_to_window(param.mlx, img, 0, 0) == -1)
	{
		mlx_close_window(param.mlx);
		printf("Error\ndisplay image\n");
		exit(EXIT_FAILURE);
	}

	//
	mlx_loop_hook(param.mlx, ft_printcub3d, &param);
	mlx_loop_hook(param.mlx, ft_hook_keys, &param);

	//
	mlx_loop(param.mlx);
	mlx_terminate(param.mlx);
}
