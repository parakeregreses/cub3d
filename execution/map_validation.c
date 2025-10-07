/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:22 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/07 13:33:51 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	check_valid_map_name(char *str)
{
	if (ft_strlen(str) < 5 || !ft_strnstr(&str[ft_strlen(str) - 4], ".cub", 4))
		return (1);
	return (0);
}

void	check_valid_map(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (line[1] != '\0')
			ft_printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	if (line)
		free(line);
}
