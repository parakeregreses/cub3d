/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/14 07:52:42 by quclaque         ###   ########.fr       */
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

double	ray_casting_horizontal(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	// double	delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	// if (y_sign > 0)
	// 	delta = wall_size - (int)(player.y) % (wall_size);
	// else
	// 	delta = (int)(player.y) % (wall_size);
	// printf("player.y = %f, delta = %f\n", player.y, delta);
	// ray.y = player.y + y_sign * delta; // a modifier si le joueur n'est pas au centre de sa case
	// ray.x = player.x + x_sign * ft_abs(tan(angle)) * delta;

	ray.y = player.y + y_sign * (wall_size) / 2; // a modifier si le joueur n'est pas au centre de sa case
	ray.x = player.x + x_sign * ft_abs(tan(angle)) * (wall_size) / 2; //  + x_sign * 
	//printf("rayx = %f, rayy = %f\n", ray.x, ray.y);
	while (0 <= ray.x && ray.x <= mapx * (wall_size) && 0 <= ray.y && ray.y <= mapy * (wall_size))
	{
		map_coord = coord_to_map(ray);
		if (y_sign < 0 && map_coord.y >= 1)
			map_coord.y = map_coord.y - 1;
		if (y_sign > 0 && map_coord.y < (mapy - 1))
			map_coord.y = map_coord.y + 1;
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (wall_distance(player, ray));
		ray.y = ray.y + y_sign * (wall_size);
		ray.x = ray.x + x_sign * ft_abs(tan(angle)) * (wall_size);
	}
	return (wall_distance(player, ray));
}

double	ray_casting_vertical(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;
	// double delta;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	// if (x_sign > 0)
	// 	delta = wall_size - (int)(player.x) % (wall_size);
	// else
	// 	delta = (int)(player.x) % (wall_size);
	// printf("player.x = %f, delta = %f\n", player.x, delta);
	// ray.x = player.x + x_sign * delta;
	// ray.y = player.y + y_sign * delta * ft_abs(tan(angle));
	ray.x = player.x + x_sign * (wall_size) / 2;
	ray.y = player.y + y_sign * (wall_size) / (2 * ft_abs(tan(angle)));
	// printf("rayx = %f, rayy = %f\n", ray.x, ray.y);
	while (0 <= ray.x && ray.x <= (mapx * (wall_size)) && 0 <= ray.y && ray.y <= (mapy * (wall_size)))
	{
		map_coord = coord_to_map(ray);
		if (x_sign < 0 && map_coord.x >= 1 )
			map_coord.x = map_coord.x - 1;
		if (x_sign > 0 && map_coord.x < (mapx - 1))
			map_coord.x = map_coord.x + 1;
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (wall_distance(player, ray));
		ray.x = ray.x + x_sign * (wall_size);
		ray.y = ray.y + y_sign * (wall_size) / ft_abs(tan(angle));
	}
	return (wall_distance(player, ray));
}

double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy)
{
	return (ft_min(ray_casting_horizontal(angle, map, player, mapx, mapy), ray_casting_vertical(angle, map, player, mapx, mapy)));
}
