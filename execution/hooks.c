/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 10:14:40 by jlaine-b         ###   ########.fr       */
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
		param->player.position.x = param->player.position.x - sin(ft_rad(param->player.angle)) * 10;
		param->player.position.y = param->player.position.y + cos(ft_rad(param->player.angle)) * 10;
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_S) == TRUE)
	{
		param->player.position.x = param->player.position.x + sin(ft_rad(param->player.angle)) * 10;
		param->player.position.y = param->player.position.y - cos(ft_rad(param->player.angle)) * 10;
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_A) == TRUE)
	{
		param->player.position.x = param->player.position.x + sin(ft_rad(90 - param->player.angle)) * 10;
		param->player.position.y = param->player.position.y + cos(ft_rad(90 - param->player.angle)) * 10;
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_D) == TRUE)
	{
		param->player.position.x = param->player.position.x - sin(ft_rad(90 - param->player.angle)) * 10;
		param->player.position.y = param->player.position.y - cos(ft_rad(90 - param->player.angle)) * 10;
	}
}
