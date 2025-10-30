/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_alloc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 14:02:07 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 14:11:48 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_partial_grid(char **grid, size_t rows)
{
	while (rows > 0)
		free(grid[--rows]);
	free(grid);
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

char	**alloc_grid_or_exit(char **lines, size_t height, int fd)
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

void	fill_grid_rows(char **grid, char **lines,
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
