/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:11:04 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/07 13:33:45 by quclaque         ###   ########.fr       */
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

static void	validate_rgb_payload(const char *payload, enum e_error error)
{
	const char	*cursor;
	int			count;
	int			value;
	int			digits;

	if (!payload)
		exit_message(error);
	cursor = payload;
	count = 0;
	while (count < 3)
	{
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
		cursor += digits;
		cursor = skip_space(cursor);
		count++;
		if (count < 3)
		{
			if (*cursor != ',')
				exit_message(error);
			cursor++;
		}
	}
	cursor = skip_space(cursor);
	if (*cursor == '\r')
		cursor++;
	if (*cursor == '\n')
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
			ft_printf("Texture path: '%s'\n", payload);
			rules[i].validator(payload, rules[i].error);
			seen[rules[i].index]++;
		}
		i++;
	}
}

static void	ensure_required(const int seen[], const struct s_rule rules[],
	size_t rule_count)
{
	size_t	i;

	i = 0;
	while (i < rule_count)
	{
		if (seen[rules[i].index] == 0)
			exit_message(ERR_MISSING_TOKEN);
		if (seen[rules[i].index] > 1)
			exit_message(ERR_DUPLICATE_TOKEN);
		i++;
	}
}

void	check_required_elements(const char *map_file)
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
		line = get_next_line(fd);
	}
	close(fd);
	ensure_required(seen, rules, sizeof(rules) / sizeof(rules[0]));
}
