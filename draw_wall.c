/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_wall.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 12:03:46 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/15 12:50:39 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_wall_x(int x, int height, int clr, mlx_image_t	*img);

void	ft_colorpixel(mlx_image_t *img, int x, int y, unsigned int clr)
{
	int		i;

	if (x > 0 && x < WINDOWX && y > 0 && y < WINDOWX)
	{
		i = (int)x + (int)y * (int)WINDOWX;
		((unsigned int *) img->pixels)[(int) i] = clr;
	}
}
