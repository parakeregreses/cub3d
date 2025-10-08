/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:11:04 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/08 09:34:01 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdio.h>

static void	validate_texture_payload(const char *payload, enum e_error error)
{
	if (!payload)
		exit_message(error);
	if (payload[0] == '\0' || payload[0] == '\n')
		exit_message(error);
}

static const char	*parse_rgb_component(const char *cursor, enum e_error error)
{
	int	value;
	int	digits;

	cursor = skip_space(cursor);
	value = 0;
	digits = 0;
	while (cursor[digits] && ft_isdigit(cursor[digits]))
	{
		value = value * 10 + (cursor[digits] - '0');
		if (value > 255)
			exit_message(error);
		digits++;
	}
	if (digits == 0)
		exit_message(error);
	return (skip_space(cursor + digits));
}

static void	validate_rgb_payload(const char *payload, enum e_error error)
{
	const char	*cursor;
	int			i;

	if (!payload)
		exit_message(error);
	cursor = payload;
	i = 0;
	while (i < 3)
	{
		cursor = parse_rgb_component(cursor, error);
		if (++i < 3)
		{
			if (*cursor != ',')
				exit_message(error);
			cursor = skip_space(cursor + 1);
		}
	}
	cursor = skip_space(cursor);
	while (*cursor == '\r' || *cursor == '\n')
		cursor++;
	cursor = skip_space(cursor);
	if (*cursor != '\0')
		exit_message(error);
}

static void	process_line(char *line, int seen[],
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
			rules[i].validator(payload, rules[i].error);
			seen[rules[i].index]++;
		}
		i++;
	}
}

int enough_elements_seen(const int seen[])
{
	return (seen[TOKEN_NO] && seen[TOKEN_SO] && seen[TOKEN_WE]
		&& seen[TOKEN_EA] && seen[TOKEN_F] && seen[TOKEN_C]);
}

int check_required_elements(const char *map_file)
{
	char				*line;
	int					fd;
	int					seen[TOKEN_COUNT];
	const struct s_rule	rules[] = {
	{"NO", validate_texture_payload, ERR_NO_PATH, TOKEN_NO},
	{"SO", validate_texture_payload, ERR_SO_PATH, TOKEN_SO},
	{"WE", validate_texture_payload, ERR_WE_PATH, TOKEN_WE},
	{"EA", validate_texture_payload, ERR_EA_PATH, TOKEN_EA},
	{"F", validate_rgb_payload, ERR_F_COLOR, TOKEN_F},
	{"C", validate_rgb_payload, ERR_C_COLOR, TOKEN_C},
	};

	fd = open(map_file, O_RDONLY);
	if (fd < 0)
		exit_message(ERR_FILE_OPEN);
	ft_bzero(seen, sizeof(seen));
	line = get_next_line(fd);
	while (line)
	{
		process_line(line, seen, rules, sizeof(rules) / sizeof(rules[0]));
		free(line);
		if (enough_elements_seen(seen))
			break ;
		line = get_next_line(fd);
	}
	ensure_required(seen, rules, sizeof(rules) / sizeof(rules[0]), fd);
	return (fd);
}
	