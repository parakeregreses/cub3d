/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_payload.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:00:08 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 12:02:04 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

void	validate_texture_payload(const char *pay, enum e_error err, int fd)
{
	char	*path;

	if (!pay)
		exit_message_with_fd(err, fd);
	path = dup_trim_texture(pay, fd);
	if (path[0] == '\0')
	{
		free(path);
		exit_message_with_fd(err, fd);
	}
	check_texture_path(path, fd);
	free(path);
}
