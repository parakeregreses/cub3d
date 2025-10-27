/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:22:17 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 21:09:07 by jlaine-b         ###   ########.fr       */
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
	textures->N = mlx_load_png(initial_data.north);
	if (textures->N == NULL)
		error = texture_error(initial_data.north);
	textures->W = mlx_load_png(initial_data.west);
	if (textures->W == NULL)
		error = texture_error(initial_data.west);
	textures->E = mlx_load_png(initial_data.east);
	if (textures->E == NULL)
		error = texture_error(initial_data.east);
	textures->S = mlx_load_png(initial_data.south);
	if (textures->S == NULL)
		error = texture_error(initial_data.south);
	if (error > 0)
		return (NULL);
	return (textures);
}
