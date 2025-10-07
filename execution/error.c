/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 12:10:00 by quclaque          #+#    #+#             */
/*   Updated: 2025/10/07 13:33:53 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static const char	*get_error_message(enum e_error error)
{
	static const char	*messages[ERR_COUNT] = {
	[ERR_NO_PATH] = "NO texture definition missing path",
	[ERR_SO_PATH] = "SO texture definition missing path",
	[ERR_WE_PATH] = "WE texture definition missing path",
	[ERR_EA_PATH] = "EA texture definition missing path",
	[ERR_F_COLOR] = "Invalid floor color definition",
	[ERR_C_COLOR] = "Invalid ceiling color definition",
	[ERR_INVALID_TOKEN] = "Invalid token in map file",
	[ERR_DUPLICATE_TOKEN] = "Duplicate element definitions found in map file",
	[ERR_MISSING_TOKEN] = "Missing one or more required elements (NO...",
	[ERR_INVALID_MAP] = "Invalid or unreadable map file",
	[ERR_FILE_OPEN] = "Could not open map file",
	[ERR_NO_FILE_PROVIDED] = "No map file provided",
	[ERR_BAD_EXTENSION] = "Wrong map file extension or not a valid file",
	[ERR_MLX_INIT] = "MLX initialization failed",
	[ERR_MLX_WINDOW] = "MLX window creation failed",
	};

	if ((size_t)error >= ERR_COUNT || !messages[error])
		return ("Unknown error");
	return (messages[error]);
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
