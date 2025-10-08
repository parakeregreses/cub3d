/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 17:13:47 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ensure_valid_map(char *map_file)
{
	int	fd;

	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	check_valid_map(fd);
	close(fd);
	return (0);
}

int	main(int argc, char **argv)
{
	char	**map;
	t_2d	player;
	double		**h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	ensure_valid_map(argv[1]);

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
