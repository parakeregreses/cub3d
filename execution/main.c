/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 13:41:09 by jlaine-b         ###   ########.fr       */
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

int	texture_error(char *texture)
{
	printf("%s is not a valid texture\n", texture);
	return (1);
}

t_texture	*load_textures(t_data initial_data)
{	
	t_texture	*textures;
	int			error;

	error = 0;
	textures = malloc(sizeof(t_texture));
	textures->N = mlx_load_png(initial_data.north);
	if (textures->N == NULL)
		error = texture_error(initial_data.north);
	textures->W = mlx_load_png(initial_data.west);
	if (textures->W == NULL)
		error = texture_error(initial_data.west);
	textures->E = mlx_load_png(initial_data.east);
	if (textures->E == NULL)
		error = texture_error(initial_data.east);
	textures->S = mlx_load_png(initial_data.south);
	if (textures->S == NULL)
		error = texture_error(initial_data.south);
	if (error > 0)
		return (NULL);
	return (textures);
}

t_data	parsing(int argc, char **argv)
{
	t_data	initial_data;

	(void) argc;
	(void) argv;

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
	return (initial_data);
}

void	launch_window(t_param param, t_heights *h)
{
	param.mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (param.mlx == NULL)
	{
		printf("Error\nmlx = NULL\n");
		free(h);
		exit(EXIT_FAILURE);
	}
	param.img = mlx_new_image(param.mlx, WINDOWX, WINDOWY);
	if (param.img == NULL)
	{
		mlx_close_window(param.mlx);
		printf("Error\nimg = NULL\n");
		free(h);
		exit(EXIT_FAILURE);
	}
	if (mlx_image_to_window(param.mlx, param.img, 0, 0) == -1)
	{
		mlx_close_window(param.mlx);
		printf("Error\ndisplay image\n");
		free(h);
		exit(EXIT_FAILURE);
	}
	mlx_loop_hook(param.mlx, printcub3d, &param);
	mlx_loop_hook(param.mlx, ft_hook_keys, &param);
	mlx_loop(param.mlx);
	mlx_close_window(param.mlx);
	mlx_terminate(param.mlx);
}

int	main(int argc, char **argv)
{
	t_data	initial_data;
	t_param		param;
	t_heights	*h;

	initial_data = parsing(argc, argv);
	param.map = initial_data.map;
	param.textures = load_textures(initial_data);
	if (param.textures == NULL)
		return (1);
	param.player.position = map_to_coord(2, 5, 0);
	param.player.angle = 180;
	param.inv_distance = (2 * tan(OMEGA / 2)) / WINDOWX;
	h = alloc_h();
	param.h = h;
	launch_window(param, h);
	free(h);
	free(param.textures);
}
