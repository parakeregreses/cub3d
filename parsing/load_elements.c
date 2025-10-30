/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_elements.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:22:17 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:31:17 by quclaque         ###   ########.fr       */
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

static int	parse_rgb_component(char **cursor, int *value)
{
	char	*ptr;
	long	acc;

	ptr = (char *)skip_space(*cursor);
	if (!ptr || !ft_isdigit(*ptr))
		return (0);
	acc = 0;
	while (ft_isdigit(*ptr))
	{
		acc = acc * 10 + (*ptr - '0');
		if (acc > 255)
			return (0);
		ptr++;
	}
	*cursor = ptr;
	*value = (int)acc;
	return (1);
}

static int	convert_to_rgb(char *cursor, const char *token, int *dst, int rgb[3])
{
	if (*cursor != '\0')
		return (0);
	if (*token == 'F')
		*dst = rgb_to_hex((unsigned char)rgb[2], (unsigned char)rgb[1],
				(unsigned char)rgb[0], 0xff);
	else if (*token == 'C')
		*dst = rgb_to_hex((unsigned char)rgb[2], (unsigned char)rgb[1],
				(unsigned char)rgb[0], 0xff);
	return (1);
}

static int	load_color_token(char *line, const char *token, int *dst)
{
	char	*cursor;
	char	*payload;
	int		rgb[3];
	int		i;

	i = 0;
	payload = (char *)match_token(line, token);
	if (!payload)
		return (0);
	trim_newline(payload);
	cursor = payload;
	while (i < 3)
	{
		if (!parse_rgb_component(&cursor, &rgb[i]))
			return (0);
		if (++i < 3)
		{
			cursor = (char *)skip_space(cursor);
			if (*cursor != ',')
				return (0);
			cursor++;
		}
	}
	return (convert_to_rgb(cursor, token, dst, rgb));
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
