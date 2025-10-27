/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 13:06:03 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	ft_hook_moves2(t_param *param, double increasex, double increasey, int speed);
void	ft_hook_moves(t_param *param, double increasex, double increasey, int speed);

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
	double	increasey;
	double	increasex;
	int		speed;
	int		turn_speed;
	
	increasex = 0;
	increasey = 0;
	speed = 100;
	turn_speed = 5;
	param = (t_param *) param1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(param->mlx);
	if (mlx_is_key_down(param->mlx, MLX_KEY_LEFT) == TRUE)
		param->player.angle = param->player.angle - turn_speed;
	if (mlx_is_key_down(param->mlx, MLX_KEY_RIGHT) == TRUE)
		param->player.angle = param->player.angle + turn_speed;
	ft_hook_moves(param, increasex, increasey, speed);
}

void	ft_hook_moves(t_param *param, double increasex, double increasey, int speed)
{
	if (mlx_is_key_down(param->mlx, MLX_KEY_W) == TRUE)
	{
		increasex = -sin(ft_rad(param->player.angle)) * speed;
		increasey = cos(ft_rad(param->player.angle)) * speed;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_S) == TRUE)
	{
		increasex = sin(ft_rad(param->player.angle)) * speed;
		increasey = -cos(ft_rad(param->player.angle)) * speed;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	ft_hook_moves2(param, increasex, increasex, speed);
}

void	ft_hook_moves2(t_param *param, double increasex, double increasey, int speed)
{
	if (mlx_is_key_down(param->mlx, MLX_KEY_A) == TRUE)
	{
		increasex = sin(ft_rad(90 - param->player.angle)) * speed;
		increasey = cos(ft_rad(90 - param->player.angle)) * speed;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_D) == TRUE)
	{
		increasex = -sin(ft_rad(90 - param->player.angle)) * speed;
		increasey = -cos(ft_rad(90 - param->player.angle)) * speed;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
}
