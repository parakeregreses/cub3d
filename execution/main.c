/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/10/08 10:14:52 by quclaque         ###   ########.fr       */
=======
/*   Updated: 2025/10/08 16:38:19 by jlaine-b         ###   ########.fr       */
>>>>>>> 816e525bb1d3d2ede4c2424c4aa5f069ee9404b5
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

<<<<<<< HEAD
void	front_wall(char **map, t_2d player, mlx_image_t	*img, int clr)
{
	int	i;
	int x;

	(void) img;

	i = 1;
	while (map[(int) player.x - i] && map[(int) player.x - i][(int) player.y] && map[(int) player.x - i][(int) player.y] != '1') // si regarde vers nord : x - i. si vers sud : x + i. si vers est : y + i. si vers ouest : y + i
		printf("i = %d\n", i++);
	printf("c'est parti ! i = %d\n", i);
	x = (WINDOWX - wall_size)/2;
	while (x < WINDOWX/2 + (WINDOWX - wall_size)/2)
		draw_x(x++, wall_size/i, clr, img);
}

int	ensure_valid_map(t_data *data, char *map_file)
{
	int	fd;

	(void)data;
	if (check_valid_map_name(map_file))
		exit_message(ERR_BAD_EXTENSION);
	fd = check_required_elements(map_file);
	check_valid_map(fd);
	close(fd);
	return (0);
}

int	main(int argc, char **argv)
=======
int	main(void)
>>>>>>> 816e525bb1d3d2ede4c2424c4aa5f069ee9404b5
{
	char	**map;
	t_2d	player;
<<<<<<< HEAD
	double		**h;
	t_data	data;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	ensure_valid_map(&data, argv[1]);
=======
	double	**h;
>>>>>>> 816e525bb1d3d2ede4c2424c4aa5f069ee9404b5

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
