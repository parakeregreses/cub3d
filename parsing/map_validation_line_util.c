/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation_line_util.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 13:56:24 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 13:56:34 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	validate_line_characters(const char *line, int fd)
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

void	trim_line_end(char *line)
{
	size_t	len;

	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
	{
		line[len - 1] = '\0';
		len--;
	}
}
