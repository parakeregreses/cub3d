/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:22 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 14:11:36 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static char	**create_padded_map(char **lines, t_map_size *size,
	int *player_count, int fd)
{
	t_grid_params	params;
	char			**grid;
	size_t			height;
	size_t			width;

	strip_uniform_leading_padding(lines);
	height = tab_size(lines);
	width = get_max_width(lines);
	grid = alloc_grid_or_exit(lines, height, fd);
	params.width = width;
	params.player_count = player_count;
	*player_count = 0;
	fill_grid_rows(grid, lines, &params, fd);
	grid[height] = NULL;
	size->width = width;
	size->height = height;
	return (grid);
}

static void	ensure_inner_cell_closed(char **grid, size_t x, size_t y, int fd)
{
	if (grid[y - 1][x] == ' ' || grid[y + 1][x] == ' '
		|| grid[y][x - 1] == ' ' || grid[y][x + 1] == ' '
		|| grid[y - 1][x - 1] == ' ' || grid[y - 1][x + 1] == ' '
		|| grid[y + 1][x - 1] == ' ' || grid[y + 1][x + 1] == ' ')
		abort_with_grid_error(grid, ERR_MAP_NOT_CLOSED, fd);
}

static void	validate_enclosure(char **grid, size_t width, size_t height, int fd)
{
	size_t	y;
	size_t	x;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (x < width)
		{
			if (is_walkable(grid[y][x]))
			{
				if (x == 0 || y == 0 || x == width - 1 || y == height - 1)
					abort_with_grid_error(grid, ERR_MAP_NOT_CLOSED, fd);
				ensure_inner_cell_closed(grid, x, y, fd);
			}
			x++;
		}
		y++;
	}
}

int	check_valid_map_name(char *str)
{
	char	*basename;
	size_t	len;

	if (!str)
		return (1);
	len = ft_strlen(str);
	if (len <= 4)
		return (1);
	if (ft_strncmp(str + len - 4, ".cub", 4) != 0)
		return (1);
	basename = ft_strrchr(str, '/');
	if (basename)
		basename++;
	else
		basename = str;
	if (ft_strlen(basename) <= 4)
		return (1);
	return (0);
}

char	**check_valid_map(int fd, size_t *map_width, size_t *map_height)
{
	t_map_size	size;
	char		**map_lines;
	char		**grid;
	int			player_count;

	map_lines = collect_map_lines(fd);
	grid = create_padded_map(map_lines, &size, &player_count, fd);
	free_tab((void **)map_lines);
	if (player_count == 0)
		abort_with_grid_error(grid, ERR_PLAYER_MISSING, fd);
	if (player_count > 1)
		abort_with_grid_error(grid, ERR_PLAYER_MULTIPLE, fd);
	validate_enclosure(grid, size.width, size.height, fd);
	validate_map_connected(grid, size.width, size.height, fd);
	if (size.width == 0 || size.height == 0 || size.width > INT_MAX
		|| size.height > INT_MAX)
		abort_with_grid_error(grid, ERR_INVALID_MAP, fd);
	if (map_width)
		*map_width = (int)size.width;
	if (map_height)
		*map_height = (int)size.height;
	return (grid);
}
