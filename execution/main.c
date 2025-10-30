/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:18:25 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:42:23 by quclaque         ###   ########.fr       */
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

int	main(int argc, char **argv)
{
	t_param		param;
	t_heights	*h;

	if (argc < 2)
		exit_message(ERR_NO_FILE_PROVIDED);
	param.map = init_map(argv[1], &param);
	print_map(param.map);
	printf("texture:%d\n", param.textures->s->width);
	printf("player: %f, %f\n", param.player.position.x,
		param.player.position.y);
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
