/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:04:44 by quclaque         ###   ########.fr       */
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

void	set_orientation(t_player *player, char player_char)
{
	if (player_char == 'N')
		player->angle = 90;
	else if (player_char == 'S')
		player->angle = 270;
	else if (player_char == 'E')
		player->angle = 180;
	else if (player_char == 'W')
		player->angle = 0;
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
				set_orientation(player, map[x][y]);
				map[x][y] = '0';
			}
			y++;
		}
		x++;
	}
}

static char	**init_map(char *map_file, t_param *param)
{
	char	**map;
	int		fd;

	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	map = check_valid_map(fd, &param->mapy, &param->mapx);
	param->textures = load_elements(map_file, param);
	set_player(map, &param->player);
	close(fd);
	return (map);
}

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

/* t_data	parsing(void)
{
	t_data	initial_data;

	initial_data.map = malloc(sizeof(char *) * 5);
	initial_data.map[0] = ft_strdup("1111111");
	initial_data.map[1] = ft_strdup("1010001");
	initial_data.map[2] = ft_strdup("10000N1");
	initial_data.map[3] = ft_strdup("1111111");
	initial_data.map[4] = NULL;
	initial_data.north = "./textures/alien.png";
	initial_data.south = "./textures/pimpkin.png";
	initial_data.east = "./textures/pimpkin.png";
	initial_data.west = "./textures/pimpkin.png";
	initial_data.mapx = 4; // test
	initial_data.mapy = 7; // test
	// initial_data.floor = 0xffdabe93;
	// initial_data.ceiling = 0xffabf8a3;
	return (initial_data);
} */

int	main(int argc, char **argv)
{
	//t_data		initial_data;
	t_param		param;
	t_heights	*h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	param.map = init_map(argv[1], &param);
	print_map(param.map);
	printf("texture:%d\n", param.textures->s->width);
	printf("player: %f, %f\n", param.player.position.x, param.player.position.y);
	printf("%zu %zu\n", param.mapx, param.mapy);
	if (param.textures == NULL)
		return (1);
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
	free_tab((void **)param.map);
}
