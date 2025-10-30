/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_elements.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:22:17 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:44:55 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	texture_error(const char *texture)
{
	printf("%s is not a valid texture\n", texture);
	return (1);
}

void	trim_newline(char *payload)
{
	size_t	i;

	i = 0;
	while (payload[i])
	{
		if (payload[i] == '\n')
			payload[i] = '\0';
		i++;
	}
}

static int	load_texture_token(char *line, const char *token,
	mlx_texture_t **slot)
{
	char			*payload;
	mlx_texture_t	*texture;

	payload = (char *)match_token(line, token);
	if (!payload)
		return (0);
	trim_newline(payload);
	texture = mlx_load_png(payload);
	if (!texture)
		texture_error(payload);
	else
		*slot = texture;
	return (1);
}

static int	handle_texture_line(char *line, t_texture *textures)
{
	if (load_texture_token(line, "NO", &textures->n))
		return (1);
	if (load_texture_token(line, "SO", &textures->s))
		return (1);
	if (load_texture_token(line, "WE", &textures->w))
		return (1);
	if (load_texture_token(line, "EA", &textures->e))
		return (1);
	return (0);
}

t_texture	*load_elements(char *map_file, t_param *param)
{
	t_texture		*textures;
	char			*line;
	int				fd;

	textures = malloc(sizeof(t_texture));
	if (!textures)
		return (NULL);
	ft_bzero(textures, sizeof(t_texture));
	fd = open(map_file, O_RDONLY);
	if (fd < 0)
	{
		perror("Error opening map file for textures");
		free(textures);
		return (NULL);
	}
	line = get_next_line(fd);
	while (line)
	{
		if (!handle_texture_line(line, textures))
			handle_color_line(line, param);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (textures);
}
