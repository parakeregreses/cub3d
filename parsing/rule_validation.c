/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:11:04 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/30 11:55:01 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdio.h>

static int	is_texture_whitespace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

static char	*dup_trim_texture(const char *payload, int fd)
{
	const char	*start;
	const char	*end;
	size_t		len;
	char		*trimmed;

	start = skip_space(payload);
	end = start + ft_strlen(start);
	while (end > start && is_texture_whitespace(*(end - 1)))
		end--;
	len = (size_t)(end - start);
	trimmed = ft_substr(start, 0, len);
	if (!trimmed)
		exit_message_with_fd(ERR_MALLOC_FAIL, fd);
	return (trimmed);
}

static void	check_texture_path(const char *path, int fd)
{
	int	texture_fd;

	texture_fd = open(path, O_RDONLY);
	if (texture_fd < 0)
	{
		write(1, "Error\n", 6);
		perror(path);
		close(fd);
		exit(1);
	}
	close(texture_fd);
}

static void	validate_texture_payload(const char *payload, enum e_error error, int fd)
{
	char	*path;

	if (!payload)
		exit_message_with_fd(error, fd);
	path = dup_trim_texture(payload, fd);
	if (path[0] == '\0')
	{
		free(path);
		exit_message_with_fd(error, fd);
	}
	check_texture_path(path, fd);
	free(path);
}

static const char	*parse_rgb_component(const char *cursor, enum e_error error, int fd)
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
			exit_message_with_fd(error, fd);
		digits++;
	}
	if (digits == 0)
		exit_message_with_fd(error, fd);
	return (skip_space(cursor + digits));
}

static void	validate_rgb_payload(const char *payload, enum e_error error, 
	int fd)
{
	const char	*cursor;
	int			i;

	if (!payload)
		exit_message_with_fd(error, fd);
	cursor = payload;
	i = 0;
	while (i < 3)
	{
		cursor = parse_rgb_component(cursor, error, fd);
		if (++i < 3)
		{
			if (*cursor != ',')
				exit_message_with_fd(error, fd);
			cursor = skip_space(cursor + 1);
		}
	}
	cursor = skip_space(cursor);
	while (*cursor == '\r' || *cursor == '\n')
		cursor++;
	cursor = skip_space(cursor);
	if (*cursor != '\0')
		exit_message_with_fd(error, fd);
}

static int	is_line_blank_rule(const char *line)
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

static enum e_line_kind	process_line(char *line, int seen[],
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
	if (is_line_blank_rule(line))
		return (LINE_KIND_BLANK);
	if (looks_like_map_start(line))
		return (LINE_KIND_MAP);
	return (LINE_KIND_UNKNOWN);
}

int	enough_elements_seen(const int seen[])
{
	return (seen[TOKEN_NO] && seen[TOKEN_SO] && seen[TOKEN_WE]
		&& seen[TOKEN_EA] && seen[TOKEN_F] && seen[TOKEN_C]);
}

static void	init_rules(struct s_rule rules[6], int fd)
{
	rules[0] = (struct s_rule){"NO", validate_texture_payload, ERR_NO_PATH,
		TOKEN_NO, fd};
	rules[1] = (struct s_rule){"SO", validate_texture_payload, ERR_SO_PATH,
		TOKEN_SO, fd};
	rules[2] = (struct s_rule){"WE", validate_texture_payload, ERR_WE_PATH,
		TOKEN_WE, fd};
	rules[3] = (struct s_rule){"EA", validate_texture_payload, ERR_EA_PATH,
		TOKEN_EA, fd};
	rules[4] = (struct s_rule){"F", validate_rgb_payload, ERR_F_COLOR,
		TOKEN_F, fd};
	rules[5] = (struct s_rule){"C", validate_rgb_payload, ERR_C_COLOR,
		TOKEN_C, fd};
}

static void	parse_lines(int fd, int seen[], struct s_rule rules[])
{
	enum e_line_kind	kind;
	char				*line;


	line = get_next_line(fd);
	while (line)
	{
		kind = process_line(line, seen, rules, 6);
		if ((kind == LINE_KIND_MAP || kind == LINE_KIND_UNKNOWN)
			&& !enough_elements_seen(seen))
		{
			free(line);
			exit_message_with_fd(ERR_ELEMENT_ORDER, fd);
		}
		free(line);
		if (enough_elements_seen(seen))
			break ;
		line = get_next_line(fd);
	}
}

int	check_required_elements(const char *map_file)
{
	struct s_rule	rules[6];
	int				fd;
	int				seen[TOKEN_COUNT];

	fd = open(map_file, O_RDONLY);
	if (fd < 0)
		exit_message(ERR_FILE_OPEN);
	init_rules(rules, fd);
	ft_bzero(seen, sizeof(seen));
	parse_lines(fd, seen, rules);
	ensure_required(seen, rules, 6, fd);
	return (fd);
}
