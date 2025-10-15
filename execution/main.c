/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/15 07:49:54 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	print_map(char **map)
{
	int	i;

	i = 0;
	while (map[i])
	{
		ft_printf("%s\n", map[i]);
		i++;
	}
}

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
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
				player->angle = 0;
				map[x][y] = '0';
			}
			y++;
		}
		x++;
	}
}

char	**ensure_valid_map(char *map_file, size_t *map_width, size_t *map_height)
{
	char	**map;
	int		fd;

	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	map = check_valid_map(fd, map_width, map_height);
	close(fd);
	return (map);
}

// on cree un tableau de double h
// h[0][xscreen] = angle pour lequel xscreen
// h[1][xscreen] = hauteur percue du mur en xscreen
// h[2][xscreen] = x mur
// h[3][xscreen] = y mur
// h[4][xscreen] = horizontal ou vertical

double	**alloc_h(void)
{
	double	**h;
	int		i;

	h = malloc(sizeof(double **) * 6);
	if (h == NULL)
	{
		write(2, "malloc error\n", 13);
		exit(EXIT_FAILURE);
	}
	i = 0;
	while (i < 5)
	{
		h[i] = malloc(sizeof(double *) * WINDOWX);
		if (h[i++] == NULL)
		{
			free_tab((void **)h);
			write(2, "malloc error\n", 13);
			exit(EXIT_FAILURE);
		}
	}
	return (h);
}

int	main(int argc, char **argv)
{
	size_t		map_width;
	size_t		map_height;
	t_param		param;
	double		inv_distance;
	double		**h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	param.map = ensure_valid_map(argv[1], &map_width, &map_height);
	print_map(param.map);
	free_tab((void **)param.map);
	//set_player(param.map, &param.player);

	inv_distance = (2 * tan(OMEGA / 2)) / WINDOWX;
	h = alloc_h();
	param.map = malloc(sizeof(char *) * 5);
	param.map[0] = ft_strdup("1111111");
	param.map[1] = ft_strdup("1010001");
	param.map[2] = ft_strdup("10000N1");
	param.map[3] = ft_strdup("1111111");
	param.map[4] = NULL;
	param.player.position = map_to_coord(2, 5, 0);
	param.player.angle = 90;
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
	mlx_loop_hook(param.mlx, printcub3d, &param);
	mlx_loop_hook(param.mlx, ft_hook_keys, &param);
	mlx_loop(param.mlx);
	mlx_close_window(param.mlx);
	mlx_terminate(param.mlx);
	free_tab((void **) h);
}
