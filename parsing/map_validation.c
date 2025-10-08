/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:22 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/08 12:29:13 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

void	check_valid_map(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		ft_printf("line = %s", line);
		free(line);
		line = get_next_line(fd);
	}
	if (line)
		free(line);
}
