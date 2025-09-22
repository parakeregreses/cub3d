/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_cub3d.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/09/22 09:46:48 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_hook(void *param)
{
	mlx_t	*mlx;

	mlx = param;
	if (mlx_is_key_down(mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(mlx);
}

void	print_cub3d()
{
	void		*id;
	mlx_image_t	*img;

	id = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
	if (id == NULL)
	{
		printf("Error\nid = NULL\n");
		exit(EXIT_FAILURE);
	}
	img = mlx_new_image(id, WINDOWX, WINDOWY);
	mlx_image_to_window(id, img, 0, 0);
	
	// drawy(info, pos, max, extremum);
	// drawx(info, pos, max, extremum);
	// draw_wall(img);
	mlx_loop_hook(id, ft_hook, id);
	mlx_loop(id);
	mlx_terminate(id);
}