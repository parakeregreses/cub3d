/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/12 13:18:12 by jlaine-b         ###   ########.fr       */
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
	// printf("sin(angle) = %f\n", sin(angle));
	if (sin(angle) > 0)
		return (-1);
	return (1);
}

//prblm de signes
double	ray_casting_horizontal(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	// printf("angle = %f, cos(angle) = %f, x = %d, y = %d\n", ft_deg(angle), cos(angle), x_sign, y_sign);
	ray.y = player.y + y_sign * (wall_size) / 2; // a modifier si le joueur n'est pas au centre de sa case
	ray.x = player.x + x_sign * ft_abs(tan(angle)) * (wall_size) / 2; //  + x_sign * 
	while (0 <= ray.x && ray.x <= mapx * (wall_size) && 0 <= ray.y && ray.y <= mapy * (wall_size))
	{
		printf("horizontal");
		map_coord = coord_to_map(ray);
		printf("(%f, %f)\n", map_coord.x, map_coord.y);
		// printf("%f, %f\n", map_coord.x, map_coord.y);
		if (y_sign < 0 && map_coord.y >= 1)// && map_coord.y < (mapy - y_sign * 1))
			map_coord.y = map_coord.y - 1;
		if (y_sign > 0 && map_coord.y < (mapy - 1))
			map_coord.y = map_coord.y + 1;
		printf("(%f, %f)=", map_coord.x, map_coord.y);
		printf("%c\n", map[(int) map_coord.x][(int) map_coord.y]);
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (wall_distance(player, ray));
		ray.y = ray.y + y_sign * (wall_size);
		ray.x = ray.x + x_sign * ft_abs(tan(angle)) * (wall_size); //  + x_sign * 
	}
	return (wall_distance(player, ray));
}

//prblm de signes
double	ray_casting_vertical(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d	ray;
	t_2d	map_coord;
	int		x_sign;
	int		y_sign;

	x_sign = ft_x_sign(angle);
	y_sign = ft_y_sign(angle);
	ray.x = player.x + x_sign * (wall_size) / 2;
	ray.y = player.y + y_sign * (wall_size) / (2 * ft_abs(tan(angle))); //  + y_sign * 
	while (0 <= ray.x && ray.x <= (mapx * (wall_size)) && 0 <= ray.y && ray.y <= (mapy * (wall_size)))
	{
		printf("vertical");
		map_coord = coord_to_map(ray);
		printf("(%f, %f)\n", map_coord.x, map_coord.y);
		if (x_sign < 0 && map_coord.x >= 1 )//&& map_coord.x < (mapx - x_sign * 1))
			map_coord.x = map_coord.x - 1;
		if (x_sign > 0 && map_coord.x < (mapx - 1))
			map_coord.x = map_coord.x + 1;
		printf("(%f, %f) = ", map_coord.x, map_coord.y);
		printf("%c\n", map[(int) map_coord.x][(int) map_coord.y]);
		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
			return (wall_distance(player, ray));
		ray.x = ray.x + x_sign * (wall_size);
		ray.y = ray.y + y_sign * (wall_size) / ft_abs(tan(angle)); //  + y_sign * 
	}
	return (wall_distance(player, ray));
}

// // deuxieme moitie de l'ecran
// double	ray_casting_horizontal2(double angle, char **map, t_2d player, int mapx, int mapy)
// {
// 	t_2d	ray;
// 	t_2d	map_coord;

// 	ray.y = player.y - (wall_size) / 2;
// 	ray.x = player.x + tan(angle) * (wall_size) / 2;
// 	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
// 	{
// 		map_coord = coord_to_map(ray);
// 		if (map_coord.y >= 1)
// 			map_coord.y = map_coord.y - 1;
// 		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
// 			return (wall_distance(player, ray));
// 		ray.y = ray.y - (wall_size);
// 		ray.x = ray.x + (wall_size) * tan(angle);
// 	}
// 	return (wall_distance(player, ray));
// }

// double	ray_casting_vertical2(double angle, char **map, t_2d player, int mapx, int mapy)
// {
// 	t_2d	ray;
// 	t_2d	map_coord;

// 	ray.x = player.x + (wall_size) / 2;
// 	ray.y = player.y - (wall_size) / (2 * tan(angle));
// 	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
// 	{
// 		map_coord = coord_to_map(ray);
// 		if (map[(int) map_coord.x][(int) map_coord.y] == '1')
// 			return (wall_distance(player, ray));
// 		ray.x = ray.x + (wall_size);
// 		ray.y = ray.y - (wall_size) / tan(angle);
// 	}
// 	return (wall_distance(player, ray));
// }

double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d map_coord = coord_to_map(player);
	printf("player : %f, %f\n", map_coord.x, map_coord.y);
	return (ft_min(ray_casting_horizontal(angle, map, player, mapx, mapy), ray_casting_vertical(angle, map, player, mapx, mapy)));
}

// double	ray_casting2(double angle, char **map, t_2d player, int mapx, int mapy)
// {
// 	return (ft_min(ray_casting_horizontal2(angle, map, player, mapx, mapy), ray_casting_vertical2(angle, map, player, mapx, mapy)));
// }
