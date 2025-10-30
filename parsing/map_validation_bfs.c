/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_bfs.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:50:27 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 11:50:49 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

void	validate_map_connected(char **grid, size_t width, size_t height, int fd)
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
