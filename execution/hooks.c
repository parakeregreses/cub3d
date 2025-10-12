/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/12 15:14:13 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_hook_keys(void *param1)
{
	t_param		*param;

	param = (t_param *) param1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(param->mlx);
	if (mlx_is_key_down(param->mlx, MLX_KEY_LEFT) == TRUE)
		param->player.angle = param->player.angle - 1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_RIGHT) == TRUE)
		param->player.angle = param->player.angle + 1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_W) == TRUE)
	{
		param->player.position.y = param->player.position.y + 1;
		param->player.position.x = param->player.position.x + 0;
	}
}

// void	print_cub3d(double **h)
// {
// 	void		*id;
// 	mlx_image_t	*img;
// 	int			i;

// 	id = mlx_init(WINDOWX, WINDOWY, "cub3d", true);
// 	if (id == NULL)
// 	{
// 		printf("Error\nid = NULL\n");
// 		exit(EXIT_FAILURE);
// 	}
// 	img = mlx_new_image(id, WINDOWX, WINDOWY);
// 	mlx_image_to_window(id, img, 0, 0);
// 	i = 0;
// 	while (i < WINDOWX)
// 	{
// 		draw_x(i, h[1][i], 0xffff009d, img);
// 		i++;
// 	}
// 	mlx_loop_hook(id, ft_hook, id);
// 	mlx_loop(id);
// 	mlx_terminate(id);
// }
