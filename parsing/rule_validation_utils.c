/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 08:30:58 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/11 13:13:11 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ensure_required(const int seen[], const struct s_rule rules[],
	size_t rule_count, int fd)
{
	size_t	i;
	size_t	who;
	size_t	who_m;
	char	*error_no_found[6];
	char	*error_multiple[6];

	(void)fd;
	i = 0;
	who = 0;
	who_m = 0;
	ft_bzero(error_no_found, sizeof(error_no_found));
	ft_bzero(error_multiple, sizeof(error_multiple));
	while (i < rule_count)
	{
		if (seen[rules[i].index] == 0)
		{
			error_no_found[who] = (char *)rules[i].token;
			who++;
			//exit_message_with_fd(ERR_MISSING_TOKEN, fd);
		}
		if (seen[rules[i].index] > 1)
		{
			error_multiple[who_m] = (char *)rules[i].token;
			who_m++;
			//exit_message_with_fd(ERR_DUPLICATE_TOKEN, fd);
		}
		i++;
	}
	if (*error_no_found)
	{
		ft_printf("Error\nMissing characters: ");
		i = 0;
		while (error_no_found[i])
		{
			ft_printf("%s", error_no_found[i]);
			i++;
			if (error_no_found[i])
				ft_printf(", ");
		}
		ft_printf("\n");
		exit(1);
	}
}
