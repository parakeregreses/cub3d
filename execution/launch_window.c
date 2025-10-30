/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch_window.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 20:23:23 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 11:40:35 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	free_exit(t_heights *h, t_texture *textures)
{
	free(h);
	free(textures);
	exit(EXIT_FAILURE);
}

void	launch_window(t_param param)
{
	param.mlx = mlx_init(WINDOWX, WINDOWY, "cub3d", false);
	if (param.mlx == NULL)
	{
		printf("Error\nmlx = NULL\n");
		free_exit(param.h, param.textures);
	}
	param.img = mlx_new_image(param.mlx, WINDOWX, WINDOWY);
	if (param.img == NULL)
	{
		mlx_close_window(param.mlx);
		printf("Error\nimg = NULL\n");
		free_exit(param.h, param.textures);
	}
	if (mlx_image_to_window(param.mlx, param.img, 0, 0) == -1)
	{
		mlx_close_window(param.mlx);
		printf("Error\ndisplay image\n");
		free_exit(param.h, param.textures);
	}
	mlx_loop_hook(param.mlx, printcub3d, &param);
	mlx_loop_hook(param.mlx, ft_hook_keys, &param);
	mlx_loop(param.mlx);
	mlx_close_window(param.mlx);
	mlx_terminate(param.mlx);
}
