/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:22:17 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 07:33:04 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	texture_error(char *texture)
{
	printf("%s is not a valid texture\n", texture);
	return (1);
}

t_texture	*load_textures(t_data initial_data)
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
}
