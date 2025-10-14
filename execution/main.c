/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 11:19:01 by quclaque         ###   ########.fr       */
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
