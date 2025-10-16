/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:22 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/16 12:48:36 by quclaque         ###   ########.fr       */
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

static int	is_map_cell(char c)
{
	return (c == '1' || is_walkable(c));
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

static void	validate_line_characters(const char *line, int fd)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (!is_valid_map_char(line[i]))
			exit_message_with_fd(ERR_INVALID_MAP_CHAR, fd);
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

static void	abort_with_grid_error(char **grid, enum e_error error, int fd)
{
	free_tab((void **)grid);
	exit_message_with_fd(error, fd);
}

static char	**append_line_or_exit(char **map_lines, char *line, int fd)
{
	char	**tmp;

	tmp = add_line_in_tab(map_lines, line);
	if (!tmp)
	{
		free(line);
		free_tab((void **)map_lines);
		exit_message_with_fd(ERR_MALLOC_FAIL, fd);
	}
	return (tmp);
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
			exit_message_with_fd(ERR_TRAILING_CHAR, fd);
		}
		free(line);
		line = get_next_line(fd);
	}
}

static void	exit_with_size_error(int fd, char ***lines, char **line,
			enum e_error error)
{
	free(*line);
	free_tab((void **)*lines);
	exit_message_with_fd(error, fd);
}

static int	process_map_line(int fd, char ***lines, char **line, int *row_count)
{
	int		status;
	size_t	len;

	status = handle_blank_line(*line, *row_count);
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
	validate_line_characters(*line, fd);
	len = ft_strlen(*line);
	if ((size_t)(*row_count + 1) > MAP_MAX_HEIGHT)
		exit_with_size_error(fd, lines, line, ERR_MAX_HEIGHT);
	if (len > MAP_MAX_WIDTH)
		exit_with_size_error(fd, lines, line, ERR_MAX_WIDTH);
	*lines = append_line_or_exit(*lines, *line, fd);
	*row_count += 1;
	*line = get_next_line(fd);
	return (1);
}

static char	**collect_map_lines(int fd)
{
	char	**lines;
	char	*line;
	int		row_count;

	lines = malloc(sizeof(char *));
	if (!lines)
		exit_message_with_fd(ERR_MALLOC_FAIL, fd);
	lines[0] = NULL;
	row_count = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (!process_map_line(fd, &lines, &line, &row_count))
			break ;
	}
	if (row_count == 0)
	{
		free_tab((void **)lines);
		exit_message_with_fd(ERR_INVALID_MAP, fd);
	}
	validate_trailing_content(fd, lines);
	close(fd);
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

static size_t	count_leading_padding(const char *line)
{
	size_t	i;

	i = 0;
	while (line[i] == ' ' || line[i] == '\t')
		i++;
	return (i);
}

static size_t	get_uniform_leading_padding(char **lines)
{
	size_t	min_padding;
	size_t	current;
	size_t	i;

	min_padding = (size_t)-1;
	i = 0;
	while (lines[i])
	{
		current = count_leading_padding(lines[i]);
		if (current < min_padding)
			min_padding = current;
		i++;
	}
	if (min_padding == (size_t)-1)
		return (0);
	return (min_padding);
}

static void	strip_uniform_leading_padding(char **lines)
{
	size_t	padding;
	size_t	i;
	size_t	len;

	padding = get_uniform_leading_padding(lines);
	if (padding == 0)
		return ;
	i = 0;
	while (lines[i])
	{
		len = ft_strlen(lines[i]);
		if (padding <= len)
			ft_memmove(lines[i], lines[i] + padding, len - padding + 1);
		else
			ft_memmove(lines[i], lines[i] + len, 1);
		i++;
	}
}

static char	*dup_row_with_padding(char *src, const t_grid_params *params)
{
	char	*row;
	size_t	i;

	row = malloc(params->width + 1);
	if (!row)
		return (NULL);
	ft_memset(row, ' ', params->width);
	row[params->width] = '\0';
	i = 0;
	while (src[i] && i < params->width)
	{
		if (is_player_char(src[i]))
			(*params->player_count)++;
		row[i] = src[i];
		i++;
	}
	return (row);
}

static char	**alloc_grid_or_exit(char **lines, size_t height, int fd)
{
	char	**grid;

	grid = malloc(sizeof(char *) * (height + 1));
	if (!grid)
	{
		free_tab((void **)lines);
		exit_message_with_fd(ERR_MALLOC_FAIL, fd);
	}
	return (grid);
}

static void	fill_grid_rows(char **grid, char **lines,
		const t_grid_params *params, int fd)
{
	size_t	i;

	i = 0;
	while (lines[i])
	{
		grid[i] = dup_row_with_padding(lines[i], params);
		if (!grid[i])
		{
			free_partial_grid(grid, i);
			free_tab((void **)lines);
			exit_message_with_fd(ERR_MALLOC_FAIL, fd);
		}
		i++;
	}
}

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

static void	find_start_cell(t_bfs_data *data, char **grid, t_queue_node *start)
{
	size_t	y;
	size_t	x;

	y = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			if (is_player_char(grid[y][x]))
			{
				start->x = x;
				start->y = y;
				return ;
			}
			x++;
		}
		y++;
	}
	abort_with_grid_error(grid, ERR_INVALID_MAP, data->fd);
}

static void	explore_neighbors(t_bfs_data *data, char **grid,
		size_t width, size_t height)
{
	t_queue_node	current;
	size_t			index;
	int				nx;
	int				ny;
	int				i;

	current = data->queue[data->head++];
	i = 0;
	while (i < 4)
	{
		nx = (int)current.x + (i == 0) - (i == 1);
		ny = (int)current.y + (i == 2) - (i == 3);
		if (nx >= 0 && ny >= 0 && (size_t)nx < width && (size_t)ny < height)
		{
			index = (size_t)ny * width + (size_t)nx;
			if (!data->visited[index] && is_map_cell(grid[ny][nx]))
			{
				data->visited[index] = 1;
				data->queue[data->tail].x = (size_t)nx;
				data->queue[data->tail].y = (size_t)ny;
				data->tail++;
			}
		}
		i++;
	}
}

static void	verify_all_connected(t_bfs_data *data, char **grid,
	unsigned char *visited)
{
	size_t	y;
	size_t	x;

	y = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			if (is_map_cell(grid[y][x]) && !visited[y * data->width + x])
				abort_with_grid_error(grid, ERR_MAP_DISCONNECTED, data->fd);
			x++;
		}
		y++;
	}
}

static t_bfs_data	*init_bfs(char **grid, size_t width, size_t height, int fd)
{
	t_bfs_data	*data;
	size_t		total;

	data = malloc(sizeof(t_bfs_data));
	if (!data)
		abort_with_grid_error(grid, ERR_MALLOC_FAIL, fd);
	total = width * height;
	data->visited = ft_calloc(total, sizeof(unsigned char));
	if (!data->visited)
	{
		free(data);
		abort_with_grid_error(grid, ERR_MALLOC_FAIL, fd);
	}
	data->queue = malloc(sizeof(t_queue_node) * total);
	if (!data->queue)
	{
		free(data->visited);
		free(data);
		abort_with_grid_error(grid, ERR_MALLOC_FAIL, fd);
	}
	data->head = 0;
	data->tail = 0;
	data->fd = fd;
	return (data);
}

static void	validate_map_connected(char **grid, size_t width, size_t height,
	int fd)
{
	t_queue_node	start;
	t_bfs_data		*data;

	data = init_bfs(grid, width, height, fd);
	data->width = width;
	data->height = height;
	find_start_cell(data, grid, &start);
	data->queue[data->tail++] = start;
	data->visited[start.y * width + start.x] = 1;
	while (data->head < data->tail)
		explore_neighbors(data, grid, width, height);
	verify_all_connected(data, grid, data->visited);
	free(data->queue);
	free(data->visited);
	free(data);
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
