/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/27 21:55:03 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// renvoie la distance du mur pour un angle donne

int	ft_y_sign(double angle)
{
	if (cos(angle) > 0)
		return (1);
	return (-1);
}

int	ft_x_sign(double angle)
{
	if (sin(angle) > 0)
		return (-1);
	return (1);
}

t_2d	ray_casting_horizontal(double angle, t_param *param)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	double	delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	delta = ((int)(param->player.position.y)) % (wall_size);
	if (y_sign > 0)
		delta = ((double)(wall_size)) - delta;
	ray.y = param->player.position.y + y_sign * delta;
	ray.x = param->player.position.x + x_sign * ft_abs(tan(angle)) * delta;
	while (0 <= ray.x && ray.x <= param->mapx * (wall_size)
		&& 0 <= ray.y && ray.y <= param->mapy * (wall_size))
	{
		map_coord = coord_to_map(ray);
		if (y_sign < 0 && map_coord.y >= 1)
			map_coord.y = map_coord.y - 1;
		if (param->map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (ray);
		ray.y = ray.y + y_sign * (wall_size);
		ray.x = ray.x + x_sign * ft_abs(tan(angle)) * (wall_size);
	}
	return (ray);
}

t_2d	ray_casting_vertical(double angle, t_param *param)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	double	delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	delta = ((int)(param->player.position.x)) % (wall_size);
	if (x_sign > 0)
		delta = ((double)(wall_size)) - delta;
	ray.x = param->player.position.x + x_sign * delta;
	ray.y = param->player.position.y + y_sign * delta / ft_abs(tan(angle));
	while (0 <= ray.x && ray.x <= (param->mapx * (wall_size))
		&& 0 <= ray.y && ray.y <= (param->mapy * (wall_size)))
	{
		map_coord = coord_to_map(ray);
		if (x_sign < 0 && map_coord.x >= 1)
			map_coord.x = map_coord.x - 1;
		if (param->map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (ray);
		ray.x = ray.x + x_sign * (wall_size);
		ray.y = ray.y + y_sign * (wall_size) / ft_abs(tan(angle));
	}
	return (ray);
}

void	ray_casting(t_heights **h, double angle, t_param *param, int x)
{
	t_2d	horizontal_ray;
	t_2d	vertical_ray;
	double	horizontal_distance;
	double	vertical_distance;

	horizontal_ray = ray_casting_horizontal(angle, param);
	vertical_ray = ray_casting_vertical(angle, param);
	horizontal_distance = wall_distance(param->player.position, horizontal_ray);
	vertical_distance = wall_distance(param->player.position, vertical_ray);
	if (horizontal_distance < vertical_distance)
	{
		h[0][x].h = height(horizontal_distance);
		h[0][x].x = horizontal_ray.x;
		h[0][x].y = horizontal_ray.y;
		h[0][x].direction = (double) HORIZONTAL;
	}
	else
	{
		h[0][x].h = height(vertical_distance);
		h[0][x].x = vertical_ray.x;
		h[0][x].y = vertical_ray.y;
		h[0][x].direction = (double) VERTICAL;
	}
}
