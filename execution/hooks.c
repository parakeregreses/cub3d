/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 21:50:54 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_hook_moves2(t_param *param, double x, double y, int speed);
void	ft_hook_moves(t_param *param, double x, double y, int speed);

int	is_wall(double x, double y, char **map)
{
	t_2d	coord;

	coord = coord_to_map2(x, y);
	if (map[(int) coord.x][(int) coord.y] == '1')
	{
		write(1, "bonk\n", 5);
		return (TRUE);
	}
	return (FALSE);
}

void	ft_hook_keys(void *param1)
{
	t_param	*param;
	double	y;
	double	x;
	int		speed;
	int		turn_speed;

	x = 0;
	y = 0;
	speed = 100;
	turn_speed = 5;
	param = (t_param *) param1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(param->mlx);
	if (mlx_is_key_down(param->mlx, MLX_KEY_LEFT) == TRUE)
		param->player.angle = param->player.angle - turn_speed;
	if (mlx_is_key_down(param->mlx, MLX_KEY_RIGHT) == TRUE)
		param->player.angle = param->player.angle + turn_speed;
	ft_hook_moves(param, x, y, speed);
}

void	ft_hook_moves(t_param *param, double x, double y, int speed)
{
	if (mlx_is_key_down(param->mlx, MLX_KEY_W) == TRUE)
	{
		x = -sin(ft_rad(param->player.angle)) * speed;
		y = cos(ft_rad(param->player.angle)) * speed;
		if (is_wall(param->player.position.x + x,
				param->player.position.y + y, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_S) == TRUE)
	{
		x = sin(ft_rad(param->player.angle)) * speed;
		y = -cos(ft_rad(param->player.angle)) * speed;
		if (is_wall(param->player.position.x + x,
				param->player.position.y + y, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
	ft_hook_moves2(param, x, x, speed);
}

void	ft_hook_moves2(t_param *param, double x, double y, int speed)
{
	if (mlx_is_key_down(param->mlx, MLX_KEY_A) == TRUE)
	{
		x = sin(ft_rad(90 - param->player.angle)) * speed;
		y = cos(ft_rad(90 - param->player.angle)) * speed;
		if (is_wall(param->player.position.x + x,
				param->player.position.y + y, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_D) == TRUE)
	{
		x = -sin(ft_rad(90 - param->player.angle)) * speed;
		y = -cos(ft_rad(90 - param->player.angle)) * speed;
		if (is_wall(param->player.position.x + x,
				param->player.position.y + y, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
}
