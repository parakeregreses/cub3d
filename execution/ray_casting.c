/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/15 07:50:03 by quclaque         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// renvoie la distance du mur pour un angle donne

double	ft_min(double n1, double n2)
{
	if (n1 < n2)
		return (n1);
	return (n2);
}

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

t_2d	ray_casting_horizontal(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	double	delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	if (y_sign > 0)
		delta = wall_size - (int)(player.y) % (wall_size);
	else
		delta = (int)(player.y) % (wall_size);
	ray.y = player.y + y_sign * delta;
	ray.x = player.x + x_sign * ft_abs(tan(angle)) * delta;
	while (0 <= ray.x && ray.x <= mapx * (wall_size) && 0 <= ray.y && ray.y <= mapy * (wall_size))
	{
		map_coord = coord_to_map(ray);
		if (y_sign < 0 && map_coord.y >= 1)
			map_coord.y = map_coord.y - 1;
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (ray);
		ray.y = ray.y + y_sign * (wall_size);
		ray.x = ray.x + x_sign * ft_abs(tan(angle)) * (wall_size);
	}
	return (ray);
}

t_2d	ray_casting_vertical(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	double	delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	if (x_sign > 0)
		delta = wall_size - (int)(player.x) % (wall_size);
	else
		delta = (int)(player.x) % (wall_size);
	ray.x = player.x + x_sign * delta;
	ray.y = player.y + y_sign * delta / ft_abs(tan(angle));
	while (0 <= ray.x && ray.x <= (mapx * (wall_size)) && 0 <= ray.y && ray.y <= (mapy * (wall_size)))
	{
		map_coord = coord_to_map(ray);
		if (x_sign < 0 && map_coord.x >= 1 )
			map_coord.x = map_coord.x - 1;
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (ray);
		ray.x = ray.x + x_sign * (wall_size);
		ray.y = ray.y + y_sign * (wall_size) / ft_abs(tan(angle));
	}
	return (ray);
}

void	ray_casting(double ***h, double angle, char **map, t_2d player, int mapx, int mapy, int x)
{
	t_2d	horizontal_ray;
	t_2d	vertical_ray;
	double	horizontal_distance;
	double	vertical_distance;

	(void)h;
	(void)x;
	horizontal_ray = ray_casting_horizontal(angle, map, player, mapx, mapy);
	vertical_ray = ray_casting_vertical(angle, map, player, mapx, mapy);
	horizontal_distance = wall_distance(player, horizontal_ray);
	vertical_distance = wall_distance(player, vertical_ray);
	if (horizontal_distance < vertical_distance)
	{
		h[0][1][x] = height(horizontal_distance);
		h[0][2][x] = horizontal_ray.x;
		h[0][3][x] = horizontal_ray.y;
		h[0][4][x] = (double) HORIZONTAL;
	}
	else
	{
		h[0][1][x] = height(vertical_distance);
		h[0][2][x] = vertical_ray.x;
		h[0][3][x] = vertical_ray.y;
		h[0][4][x] = (double) VERTICAL;
	}
	// return (ft_min(ray_casting_horizontal(angle, map, player, mapx, mapy), ray_casting_vertical(angle, map, player, mapx, mapy)));
}
