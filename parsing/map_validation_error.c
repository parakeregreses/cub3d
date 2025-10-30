/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_error.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:57:19 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 13:50:14 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	abort_with_grid_error(char **grid, enum e_error error, int fd)
{
	free_tab((void **)grid);
	exit_message_with_fd(error, fd);
}

void	exit_with_size_error(int fd, char ***lines, char **line,
			enum e_error error)
{
	free(*line);
	free_tab((void **)*lines);
	exit_message_with_fd(error, fd);
}
