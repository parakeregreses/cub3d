/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_line.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:53:04 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:53:26 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_map_start_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W');
}

static int	looks_like_map_start(const char *line)
{
	const char	*cursor;

	cursor = line;
	while (*cursor && (*cursor == ' ' || *cursor == '\t' || *cursor == '\r'))
		cursor++;
	if (*cursor == '\0' || *cursor == '\n')
		return (0);
	while (*cursor && *cursor != '\n')
	{
		if (*cursor == ' ' || *cursor == '\t' || *cursor == '\r')
		{
			cursor++;
			continue ;
		}
		if (!is_map_start_char(*cursor))
			return (0);
		cursor++;
	}
	return (1);
}

static int	is_line_blank(const char *line)
{
	size_t	idx;

	idx = 0;
	while (line[idx])
	{
		if (line[idx] != ' ' && line[idx] != '\t'
			&& line[idx] != '\n' && line[idx] != '\r')
			return (0);
		idx++;
	}
	return (1);
}

enum e_line_kind	process_line(char *line, int seen[],
	const struct s_rule rules[], size_t rule_count)
{
	const char	*payload;
	size_t		i;

	i = 0;
	while (i < rule_count)
	{
		payload = match_token(line, rules[i].token);
		if (payload)
		{
			rules[i].validator(payload, rules[i].error, rules[i].fd);
			seen[rules[i].index]++;
			return (LINE_KIND_TOKEN);
		}
		i++;
	}
	if (is_line_blank(line))
		return (LINE_KIND_BLANK);
	if (looks_like_map_start(line))
		return (LINE_KIND_MAP);
	return (LINE_KIND_UNKNOWN);
}
