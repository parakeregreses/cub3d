/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 22:35:43 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_hook_moves(t_param *param, double buffer, int speed);

void	ft_hook_keys(void *param1)
{
	t_param	*param;
	double	buffer;
	int		speed;
	int		turn_speed;

	buffer = 100;
	speed = 100;
	turn_speed = 5;
	param = (t_param *) param1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(param->mlx);
	if (mlx_is_key_down(param->mlx, MLX_KEY_LEFT) == TRUE)
		param->player.angle = param->player.angle - turn_speed;
	if (mlx_is_key_down(param->mlx, MLX_KEY_RIGHT) == TRUE)
		param->player.angle = param->player.angle + turn_speed;
	ft_hook_moves(param, buffer, speed);
}

void	ft_hook_moves(t_param *param, double buffer, int speed)
{
	ft_hook_w(param, buffer, speed);
	ft_hook_s(param, buffer, speed);
	ft_hook_a(param, buffer, speed);
	ft_hook_d(param, buffer, speed);
}
