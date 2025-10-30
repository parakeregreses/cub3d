/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_error.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:57:19 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 11:57:29 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	abort_with_grid_error(char **grid, enum e_error error, int fd)
{
	free_tab((void **)grid);
	exit_message_with_fd(error, fd);
}
