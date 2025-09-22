/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_pixel.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 09:44:35 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 10:39:58 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	colorpixel(mlx_image_t *img, int x, int y, unsigned int clr)
{
	int		i;

	if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWY)
	{
		i = (int)x + (int)y * (int)WINDOWX;
		((unsigned int *) img->pixels)[(int) i] = clr;
	}
}
