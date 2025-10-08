/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 19:02:38 by marvin           ###   ########.fr       */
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

char	**ensure_valid_map(char *map_file, int *map_width, int *map_height)
{
	int	fd;
	char	**map;

	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	map = check_valid_map(fd, map_width, map_height);
	close(fd);
	return (map);
}

int	main(int argc, char **argv)
{
	char	**map;
	t_2d	player;
	double		**h;
	int		map_width;
	int		map_height;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	map = ensure_valid_map(argv[1], &map_width, &map_height);
	print_map(map);

	map = malloc(sizeof(char *) * 5);
	map[0] = ft_strdup("1111111");
	map[1] = ft_strdup("1010001");
	map[2] = ft_strdup("10000N1");
	map[3] = ft_strdup("1111111");
	map[4] = NULL;
	player = map_to_coord(2, 5, 0);
	h = calcul(player, map, 4 * (wall_size), 7 * (wall_size));
	print_cub3d(h);
	free_tab((void **) map);
}
