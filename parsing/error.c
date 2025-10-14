/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:00 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/14 08:50:39 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

typedef struct s_error_map
{
	enum e_error	code;
	const char		*message;
}	t_error_map;

static const t_error_map	*get_error_table(void)
{
	static const t_error_map	errors[] = {
	{ERR_NO_PATH, "NO texture definition missing path"},
	{ERR_SO_PATH, "SO texture definition missing path"},
	{ERR_WE_PATH, "WE texture definition missing path"},
	{ERR_EA_PATH, "EA texture definition missing path"},
	{ERR_F_COLOR, "Invalid floor color definition"},
	{ERR_C_COLOR, "Invalid ceiling color definition"},
	{ERR_MALLOC_FAIL, "Memory allocation failed"},
	{ERR_INVALID_MAP_CHAR, "Invalid character in map layout"},
	{ERR_MAP_NOT_CLOSED, "Map must be closed by walls"},
	{ERR_PLAYER_MISSING, "Player start position missing in map"},
	{ERR_PLAYER_MULTIPLE, "Multiple player start positions found in map"},
	{ERR_MAP_DISCONNECTED, "Map walkable area must be fully connected"},
	{ERR_INVALID_MAP, "Invalid or unreadable map file"},
	{ERR_FILE_OPEN, "Could not open map file"},
	{ERR_NO_FILE_PROVIDED, "No map file provided"},
	{ERR_BAD_EXTENSION, "Wrong map file extension or not a valid file"},
	{ERR_TRAILING_CHAR, "Found blank lines or invalid characters after map"},
	{ERR_MAX_WIDTH, "Map exceeds maximum width"},
	{ERR_MAX_HEIGHT, "Map exceeds maximum height"},
	{ERR_ELEMENT_ORDER, "Unkown character(s) found in elements definition"},
	};

	return (errors);
}

static const char	*get_error_message(enum e_error error)
{
	const t_error_map	*errors;
	size_t				i;

	errors = get_error_table();
	i = 0;
	while (i < 20)
	{
		if (errors[i].code == error)
			return (errors[i].message);
		i++;
	}
	return ("Unknown error");
}

void	exit_message(enum e_error error)
{
	const char	*message;

	message = get_error_message(error);
	write(2, "Error\n", 6);
	ft_putstr_fd((char *)message, 2);
	write(2, "\n", 1);
	exit(1);
}

void	exit_message_with_fd(enum e_error error, int fd)
{
	const char	*message;

	if (fd > 2)
		close(fd);
	message = get_error_message(error);
	write(2, "Error\n", 6);
	ft_putstr_fd((char *)message, 2);
	write(2, "\n", 1);
	exit(1);
}
