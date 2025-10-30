/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/27 22:35:19 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/30 10:52:11 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_wall(double x, double y, char **map)
{
	t_2d	coord;

	coord = coord_to_map2(x, y);
	if (map[(int) coord.x][(int) coord.y] == '1')
	{
		write(1, "B O N K\n", 9);
		return (TRUE);
	}
	return (FALSE);
}

void	ft_hook_w(t_param *param, double buffer, int speed)
{
	double	x;
	double	y;
	double	bufferx;
	double	buffery;

	bufferx = buffer;
	buffery = buffer;
	if (mlx_is_key_down(param->mlx, MLX_KEY_W) == TRUE)
	{
		x = -sin(ft_rad(param->player.angle)) * speed;
		y = -cos(ft_rad(param->player.angle)) * speed;
		if (x < 0)
			bufferx = -bufferx;
		if (y < 0)
			buffery = -buffery;
		if (is_wall(param->player.position.x + x + bufferx,
				param->player.position.y + y + buffery, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
}

void	ft_hook_s(t_param *param, double buffer, int speed)
{
	double	x;
	double	y;
	double	bufferx;
	double	buffery;

	bufferx = buffer;
	buffery = buffer;
	if (mlx_is_key_down(param->mlx, MLX_KEY_S) == TRUE)
	{
		x = sin(ft_rad(param->player.angle)) * speed;
		y = cos(ft_rad(param->player.angle)) * speed;
		if (x < 0)
			bufferx = -bufferx;
		if (y < 0)
			buffery = -buffery;
		if (is_wall(param->player.position.x + x + bufferx,
				param->player.position.y + y + buffery, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
}

void	ft_hook_a(t_param *param, double buffer, int speed)
{
	double	x;
	double	y;
	double	bufferx;
	double	buffery;

	bufferx = buffer;
	buffery = buffer;
	if (mlx_is_key_down(param->mlx, MLX_KEY_A) == TRUE)
	{
		x = sin(ft_rad(90 - param->player.angle)) * speed;
		y = -cos(ft_rad(90 - param->player.angle)) * speed;
		if (x < 0)
			bufferx = -bufferx;
		if (y < 0)
			buffery = -buffery;
		if (is_wall(param->player.position.x + x + bufferx,
				param->player.position.y + y + buffery, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
}

void	ft_hook_d(t_param *param, double buffer, int speed)
{
	double	x;
	double	y;
	double	bufferx;
	double	buffery;

	bufferx = buffer;
	buffery = buffer;
	if (mlx_is_key_down(param->mlx, MLX_KEY_D) == TRUE)
	{
		x = -sin(ft_rad(90 - param->player.angle)) * speed;
		y = cos(ft_rad(90 - param->player.angle)) * speed;
		if (x < 0)
			bufferx = -bufferx;
		if (y < 0)
			buffery = -buffery;
		if (is_wall(param->player.position.x + x + bufferx,
				param->player.position.y + y + buffery, param->map) == FALSE)
		{
			param->player.position.x = param->player.position.x + x;
			param->player.position.y = param->player.position.y + y;
		}
	}
}
