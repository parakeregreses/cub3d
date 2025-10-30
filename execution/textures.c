/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:22:17 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 10:55:42 by quclaque         ###   ########.fr       */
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

unsigned int	rgb_to_hex(unsigned char r, unsigned char g,
			unsigned char b, unsigned char a)
{
	return ((a << 24) | (r << 16) | (g << 8) | b);
}

static int	load_texture_token(char *line, const char *token, mlx_texture_t **slot)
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

static int parse_rgb_component(char *cursor)
{
	int	value;
	int	digits;

	cursor = (char *)skip_space(cursor);
	value = 0;
	digits = 0;
	while (cursor[digits] && ft_isdigit(cursor[digits]))
	{
		value = value * 10 + (cursor[digits] - '0');
		digits++;
	}
	*cursor = *(cursor + digits);
	return (value);
}

static int	load_color_token(char *line, const char *token, int *dst)
{
	char	*cursor;
	char	*payload;
	int		res;
	int		i;

	i = 0;
	payload = (char *)match_token(line, token);
	if (!payload)
		return (0);
	trim_newline(payload);
	cursor = payload;
	while (i < 3)
	{
		res = parse_rgb_component(cursor);
 		if (++i < 3)
			cursor = (char *)skip_space(cursor + 1);
		printf("cursor:%d\n", res);
	}
	if (*token == 'F')
		*dst = 0xffdabe93;
	else if (*token == 'C')
		*dst = 0xffabf8a3;
	return (1);
}

static int	handle_color_line(char *line, t_param *param)
{
	if (load_color_token(line, "F", &param->floor))
		return (1);
	if (load_color_token(line, "C", &param->ceiling))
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

/* t_texture	*load_textures(t_data initial_data)
{
	t_texture	*textures;
	int			error;

	error = 0;
	textures = malloc(sizeof(t_texture));
	textures->n = mlx_load_png(initial_data.north);
	if (textures->n == NULL)
		error = texture_error(initial_data.north);
	textures->w = mlx_load_png(initial_data.west);
	if (textures->w == NULL)
		error = texture_error(initial_data.west);
	textures->e = mlx_load_png(initial_data.east);
	if (textures->e == NULL)
		error = texture_error(initial_data.east);
	textures->s = mlx_load_png(initial_data.south);
	if (textures->s == NULL)
		error = texture_error(initial_data.south);
	if (error > 0)
		return (NULL);
	return (textures);
} */
