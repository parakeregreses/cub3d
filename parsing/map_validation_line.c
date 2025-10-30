/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_line.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 13:53:26 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 13:54:08 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

char	**collect_map_lines(int fd)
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
