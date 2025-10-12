/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/12 07:59:35 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* typedef struct s_map_info
{
	int	width;
	int	height;
	int	player_row;
	int	player_col;
	char	orientation;
}t_map_info;

static int	is_player_tile(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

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

static void	locate_player(char **map, t_map_info *info)
{
	int	y;
	int	x;

	y = 0;
	while (y < info->height)
	{
		x = 0;
		while (x < info->width)
		{
			if (is_player_tile(map[y][x]))
			{
				info->orientation = map[y][x];
				info->player_row = y;
				info->player_col = x;
				map[y][x] = '0';
				return ;
			}
			x++;
		}
		y++;
	}
}

char	**ensure_valid_map(char *map_file, int *map_width, int *map_height)
{
	int	fd;
	char	**map;

	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	map = check_valid_map(fd, map_width, map_height);
	return (map);
}

int	main(int argc, char **argv)
{
	char		**map;
	t_map_info	info;
	t_2d		player;
	double		**h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	map = ensure_valid_map(argv[1], &info.width, &info.height);
	print_map(map);
	info.player_row = -1;
	info.player_col = -1;
	info.orientation = '\0';
	locate_player(map, &info);
	if (info.player_row < 0 || info.player_col < 0)
	{
		free_tab((void **)map);
		exit_message(ERR_PLAYER_MISSING);
	}
	player = map_to_coord(info.player_row, info.player_col, 0);
	(void)info.orientation;
	h = calcul(player, map, info.height * (wall_size), info.width * (wall_size));
	print_cub3d(h);
	free_tab((void **)map);
	return (0);
} */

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
				player->look.x = 0;
				player->look.y = 1;
				map[x][y] = '0';
			}
			y++;
		}
		x++;
	}
}

char	**ensure_valid_map(char *map_file, int *map_width, int *map_height)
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

int	main(int argc, char **argv)
{
	int			map_width;
	int			map_height;
	char		**map;
	t_player	player;
	double		**h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	map = ensure_valid_map(argv[1], &map_width, &map_height);
	print_map(map);
	//free_tab((void **)map);
	set_player(map, &player);

/* 	map = malloc(sizeof(char *) * 5);
	map[0] = ft_strdup("1111111");
	map[1] = ft_strdup("1010001");
	map[2] = ft_strdup("10000N1");
	map[3] = ft_strdup("1111111");
	map[4] = NULL;
	player.position = map_to_coord(2, 5, 0);
	player.look.x = 0;
	player.look.y = 1; */
	printf("beta = %f\n", ft_deg(asin(player.look.y)));
	h = calcul(player.position, map, 4 * (wall_size), 7 * (wall_size), asin(player.look.y) + ft_rad(90));
	print_cub3d(h);
	free_tab((void **) map);
}
