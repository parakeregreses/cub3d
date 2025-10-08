/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:22 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/08 19:05:34 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	is_walkable(char c)
{
	return (c == '0' || is_player_char(c));
}

static int	is_valid_map_char(char c)
{
	return (c == '0' || c == '1' || is_player_char(c) || c == ' ');
}

static int	is_line_blank(const char *line)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '\n' || line[i] == '\r')
		{
			i++;
			continue ;
		}
		if (line[i] != ' ' && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

static void	validate_line_characters(const char *line)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (!is_valid_map_char(line[i]))
			exit_message(ERR_INVALID_MAP_CHAR);
		i++;
	}
}

static void	trim_line_end(char *line)
{
	size_t	len;

	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
	{
		line[len - 1] = '\0';
		len--;
	}
}

static void	free_partial_grid(char **grid, size_t rows)
{
	while (rows > 0)
		free(grid[--rows]);
	free(grid);
}

static void	abort_with_grid_error(char **grid, enum e_error error)
{
	free_tab((void **)grid);
	exit_message(error);
}

static char	**create_line_array(void)
{
	char	**lines;

	lines = malloc(sizeof(char *));
	if (!lines)
		exit_message(ERR_INVALID_MAP);
	lines[0] = NULL;
	return (lines);
}

static char	**append_line_or_exit(char **map_lines, char *line)
{
	char	**tmp;

	tmp = add_line_in_tab(map_lines, line);
	if (!tmp)
	{
		free(line);
		free_tab((void **)map_lines);
		exit_message(ERR_INVALID_MAP);
	}
	return (tmp);
}

static void	abort_empty_map(char **lines)
{
	free_tab((void **)lines);
	exit_message(ERR_INVALID_MAP);
}

static int	handle_blank_line(char *line, int started)
{
	if (!is_line_blank(line))
		return (0);
	free(line);
	if (!started)
		return (1);
	return (-1);
}

static void	validate_trailing_content(int fd, char **map_lines)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (!is_line_blank(line))
		{
			free(line);
			free_tab((void **)map_lines);
			exit_message(ERR_INVALID_MAP);
		}
		free(line);
		line = get_next_line(fd);
	}
}

static int	process_map_line(int fd, char ***lines, char **line, int *started)
{
	int	status;

	status = handle_blank_line(*line, *started);
	if (status != 0)
	{
		if (status == -1)
		{
			*line = NULL;
			return (0);
		}
		*line = get_next_line(fd);
		return (1);
	}
	trim_line_end(*line);
	validate_line_characters(*line);
	*lines = append_line_or_exit(*lines, *line);
	*started = 1;
	*line = get_next_line(fd);
	return (1);
}

static char	**collect_map_lines(int fd)
{
	char	**lines;
	char	*line;
	int		started;

	lines = create_line_array();
	started = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!process_map_line(fd, &lines, &line, &started))
			break ;
	}
	if (!started)
		abort_empty_map(lines);
	validate_trailing_content(fd, lines);
	return (lines);
}

static size_t	get_max_width(char **lines)
{
	size_t	width;
	size_t	i;
	size_t	len;

	width = 0;
	i = 0;
	while (lines[i])
	{
		len = ft_strlen(lines[i]);
		if (len > width)
			width = len;
		i++;
	}
	return (width);
}

static char	*dup_row_with_padding(char *src, size_t width, int *player_count)
{
	char	*row;
	size_t	i;

	row = malloc(width + 1);
	if (!row)
		return (NULL);
	ft_memset(row, ' ', width);
	row[width] = '\0';
	i = 0;
	while (src[i])
	{
		if (is_player_char(src[i]))
			(*player_count)++;
		row[i] = src[i];
		i++;
	}
	return (row);
}

static char	**alloc_grid_or_exit(char **lines, size_t height)
{
	char	**grid;

	grid = malloc(sizeof(char *) * (height + 1));
	if (!grid)
	{
		free_tab((void **)lines);
		exit_message(ERR_INVALID_MAP);
	}
	return (grid);
}

static void	fill_grid_rows(char **grid, char **lines, size_t width,
		int *player_count)
{
	size_t	i;

	i = 0;
	while (lines[i])
	{
		grid[i] = dup_row_with_padding(lines[i], width, player_count);
		if (!grid[i])
		{
			free_partial_grid(grid, i);
			free_tab((void **)lines);
			exit_message(ERR_INVALID_MAP);
		}
		i++;
	}
}

static char	**create_padded_map(char **lines, size_t *width_out,
		size_t *height_out, int *player_count)
{
	char	**grid;
	size_t	height;
	size_t	width;

	height = tab_size(lines);
	width = get_max_width(lines);
	grid = alloc_grid_or_exit(lines, height);
	*player_count = 0;
	fill_grid_rows(grid, lines, width, player_count);
	grid[height] = NULL;
	*width_out = width;
	*height_out = height;
	return (grid);
}

static void	ensure_inner_cell_closed(char **grid, size_t x, size_t y)
{
	if (grid[y - 1][x] == ' ' || grid[y + 1][x] == ' '
		|| grid[y][x - 1] == ' ' || grid[y][x + 1] == ' '
		|| grid[y - 1][x - 1] == ' ' || grid[y - 1][x + 1] == ' '
		|| grid[y + 1][x - 1] == ' ' || grid[y + 1][x + 1] == ' ')
		abort_with_grid_error(grid, ERR_MAP_NOT_CLOSED);
}

static void	validate_enclosure(char **grid, size_t width, size_t height)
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
					abort_with_grid_error(grid, ERR_MAP_NOT_CLOSED);
				ensure_inner_cell_closed(grid, x, y);
			}
			x++;
		}
		y++;
	}
}

int	check_valid_map_name(char *str)
{
	size_t	len;

	if (!str)
		return (1);
	len = ft_strlen(str);
	if (len <= 4)
		return (1);
	if (ft_strncmp(str + len - 4, ".cub", 4) != 0)
		return (1);
	return (0);
}

char	**check_valid_map(int fd, int *map_width, int *map_height)
{
	char		**map_lines;
	char		**grid;
	size_t		width;
	size_t		height;
	int		player_count;

	map_lines = collect_map_lines(fd);
	grid = create_padded_map(map_lines, &width, &height, &player_count);
	free_tab((void **)map_lines);
	if (player_count == 0)
		abort_with_grid_error(grid, ERR_PLAYER_MISSING);
	if (player_count > 1)
		abort_with_grid_error(grid, ERR_PLAYER_MULTIPLE);
	validate_enclosure(grid, width, height);
	if (width == 0 || height == 0 || width > INT_MAX || height > INT_MAX)
		abort_with_grid_error(grid, ERR_INVALID_MAP);
	if (map_width)
		*map_width = (int)width;
	if (map_height)
		*map_height = (int)height;
	return (grid);
}
	