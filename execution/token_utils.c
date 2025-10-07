/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:45 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/07 13:33:48 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

const char	*skip_space(const char *str)
{
	while (*str && is_space(*str))
		str++;
	return (str);
}

const char	*match_token(const char *line, const char *token)
{
	const char	*cursor;

	cursor = skip_space(line);
	while (*token)
	{
		if (*cursor != *token)
			return (NULL);
		cursor++;
		token++;
	}
	if (!is_space(*cursor))
		return (NULL);
	cursor = skip_space(cursor);
	if (*cursor == '\0' || *cursor == '\n')
	{
		ft_printf("Token found but no payload\n");
		return (cursor);
	}
	return (cursor);
}
