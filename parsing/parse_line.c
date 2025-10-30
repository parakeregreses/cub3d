/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_line.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 11:47:45 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:55:52 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	enough_elements_seen(const int seen[])
{
	return (seen[TOKEN_NO] && seen[TOKEN_SO] && seen[TOKEN_WE]
		&& seen[TOKEN_EA] && seen[TOKEN_F] && seen[TOKEN_C]);
}

void	parse_lines(int fd, int seen[], struct s_rule rules[])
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
