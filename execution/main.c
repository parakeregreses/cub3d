/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 11:03:10 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_printcub3d(void *param1)
{
	double		**h;
	int			i;
	int			j;
	t_param		*param;
	// int			width;
	int			is_texture;
	mlx_texture_t	*texture;

	param = (t_param *) param1;
	i = 0;
	h = calcul(param->player.position, param->map, 4, 7, ft_rad(param->player.angle), param->inv_distance, param->h);
	i = 0;
	j = 0;
	is_texture = TRUE;
	texture = mlx_load_png("./text/wolftex/pics/mossy.png");
	while (i < WINDOWX)
	{
		draw_x(i, h[1][i], 0xffff009d, param->img, param->mlx, &is_texture);
		i++;
		j++;
		if (j == (int) texture->width)
		{
			j = 0;
			is_texture = TRUE;
		}
	}
}

double	**alloc_h(void)
{
	double	**h;

	h = malloc(sizeof(double **) * 2);
	if (h == NULL)
	{
		write(2, "malloc error\n", 13);
		exit(EXIT_FAILURE);
	}
	h[0] = malloc(sizeof(double *) * WINDOWX);
	if (h[0] == NULL)
	{
		free(h);
		write(2, "malloc error\n", 13);
		exit(EXIT_FAILURE);
	}
	h[1] = malloc(sizeof(double *) * WINDOWX);
	if (h[1] == NULL)
	{
		free(h[0]);
		free(h);
		write(2, "malloc error\n", 13);
		exit(EXIT_FAILURE);
	}
	return (h);
}

int	main(void)
{
	t_param		param;
	double		inv_distance;
	double		**h;

	inv_distance = (2 * tan(OMEGA / 2)) / WINDOWX;
	h = alloc_h();
	param.map = malloc(sizeof(char *) * 5);
	param.map[0] = ft_strdup("1111111");
	param.map[1] = ft_strdup("1010001");
	param.map[2] = ft_strdup("10000N1");
	param.map[3] = ft_strdup("1111111");
	param.map[4] = NULL;
	param.player.position = map_to_coord(2, 5, 0);
	param.player.angle = 180;
	param.inv_distance = inv_distance;
	param.h = h;
	param.mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (param.mlx == NULL)
	{
		printf("Error\nmlx = NULL\n");
		free_tab((void **) h);
		exit(EXIT_FAILURE);
	}
	param.img = mlx_new_image(param.mlx, WINDOWX, WINDOWY);
	if (param.img == NULL)
	{
		mlx_close_window(param.mlx);
		printf("Error\nimg = NULL\n");
		free_tab((void **) h);
		exit(EXIT_FAILURE);
	}
	if (mlx_image_to_window(param.mlx, param.img, 0, 0) == -1)
	{
		mlx_close_window(param.mlx);
		printf("Error\ndisplay image\n");
		free_tab((void **) h);
		exit(EXIT_FAILURE);
	}
	mlx_loop_hook(param.mlx, ft_printcub3d, &param);
	mlx_loop_hook(param.mlx, ft_hook_keys, &param);
	mlx_loop(param.mlx);
	mlx_close_window(param.mlx);
	mlx_terminate(param.mlx);
	free_tab((void **) h);
}
