/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rule_validation_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 08:30:58 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/12 08:17:08 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	init_report(t_token_report *report)
{
	ft_bzero(report->missing, sizeof(report->missing));
	ft_bzero(report->duplicates, sizeof(report->duplicates));
	report->missing_count = 0;
	report->duplicate_count = 0;
}

static void	collect_tokens(const int seen[], const struct s_rule rules[],
		size_t count, t_token_report *report)
{
	size_t	idx;

	idx = 0;
	while (idx < count)
	{
		if (seen[rules[idx].index] == 0)
			report->missing[report->missing_count++] = rules[idx].token;
		else if (seen[rules[idx].index] > 1)
			report->duplicates[report->duplicate_count++] = rules[idx].token;
		idx++;
	}
}

static int	has_error(const t_token_report *report)
{
	if (report->missing_count > 0)
		return (1);
	if (report->duplicate_count > 0)
		return (1);
	return (0);
}

static void	print_token_list(const char *label, const char *tokens[],
		size_t count)
{
	size_t	idx;

	if (count == 0)
		return ;
	ft_putstr_fd((char *)label, 2);
	idx = 0;
	while (idx < count)
	{
		ft_putstr_fd((char *)tokens[idx], 2);
		if (idx + 1 < count)
			ft_putstr_fd(", ", 2);
		idx++;
	}
	ft_putstr_fd("\n", 2);
}

void	ensure_required(const int seen[], const struct s_rule rules[],
	size_t rule_count, int fd)
{
	t_token_report	report;

	init_report(&report);
	collect_tokens(seen, rules, rule_count, &report);
	if (!has_error(&report))
		return ;
	if (fd > 2)
		close(fd);
	write(2, "Error\n", 6);
	print_token_list("Missing identifier(s): ",
		report.missing, report.missing_count);
	print_token_list("Duplicate identifier(s): ",
		report.duplicates, report.duplicate_count);
	exit(1);
}
