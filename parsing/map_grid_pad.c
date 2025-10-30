/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_grid_pad.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 14:05:30 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 14:09:29 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

size_t	get_max_width(char **lines)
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

void	strip_uniform_leading_padding(char **lines)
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
