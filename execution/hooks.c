/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 16:29:36 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/13 11:11:27 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_wall(double x, double y, char **map)
{
	t_2d coord;
	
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

	param = (t_param *) param1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_ESCAPE) == TRUE)
		mlx_close_window(param->mlx);
	if (mlx_is_key_down(param->mlx, MLX_KEY_LEFT) == TRUE)
		param->player.angle = param->player.angle - 1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_RIGHT) == TRUE)
		param->player.angle = param->player.angle + 1;
	if (mlx_is_key_down(param->mlx, MLX_KEY_W) == TRUE)
	{
		increasex = -sin(ft_rad(param->player.angle)) * 10;
		increasey = cos(ft_rad(param->player.angle)) * 10;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_S) == TRUE)
	{
		increasex = sin(ft_rad(param->player.angle)) * 10;
		increasey = -cos(ft_rad(param->player.angle)) * 10;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_A) == TRUE)
	{
		increasex = sin(ft_rad(90 - param->player.angle)) * 10;
		increasey = cos(ft_rad(90 - param->player.angle)) * 10;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
	if (mlx_is_key_down(param->mlx, MLX_KEY_D) == TRUE)
	{
		increasex = -sin(ft_rad(90 - param->player.angle)) * 10;
		increasey = -cos(ft_rad(90 - param->player.angle)) * 10;
		if (is_wall(param->player.position.x + increasex, param->player.position.y + increasey, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + increasex;
			param->player.position.y = param->player.position.y + increasey;
		}
	}
}
