/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 08:30:58 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/08 09:34:27 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ensure_required(const int seen[], const struct s_rule rules[],
	size_t rule_count, int fd)
{
	size_t	i;

	i = 0;
	while (i < rule_count)
	{
		if (seen[rules[i].index] == 0)
		{
			close(fd);
			exit_message(ERR_MISSING_TOKEN);
		}
		if (seen[rules[i].index] > 1)
		{
			close(fd);
			exit_message(ERR_DUPLICATE_TOKEN);
		}
		i++;
	}
}
