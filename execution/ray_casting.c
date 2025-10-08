/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 15:04:54 by jlaine-b          #+#    #+#             */
/*   Updated: 2025/10/08 16:03:47 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// renvoie la distance du mur pour un angle donne
// double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy)
// {
// 	t_2d ray;
// 	t_2d map_coord;

// 	ray.y = player.y - (wall_size)/2;
// 	ray.x = player.x - (wall_size)/(2 * tan(angle));
// 	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
// 	{
// 		map_coord = coord_to_map(ray);
// 		// printf("coordtomap1, x = %d, y = %d\n", (int) map_coord.x, (int) map_coord.y);
// 		if (map[(int) map_coord.y][(int) map_coord.x] == '1') // dans quel sens est cette map ?
// 		{
// 			// printf("1 trouve pour %d, %d\n", (int) map_coord.x, (int) map_coord.y);
// 			return (wall_distance(player, ray));
// 		}
// 		ray.y = ray.y - (wall_size);
// 		// printf("rayy = %f\n", ray.y);
// 		ray.x = ray.x - (wall_size)/tan(angle); // le signe changera selon le cote
// 		// printf("rayx = %f\n", ray.x);
// 	}
// 	// printf("error\n");
// 	return (wall_distance(player, ray));
// }

double	ft_min(double n1, double n2)
{
	if (n1 < n2)
		return (n1);
	return (n2);
}

double	ray_casting_horizontal(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d ray;
	t_2d map_coord;

	ray.y = player.y - (wall_size)/2;
	ray.x = player.x - tan(angle) * (wall_size)/2;
	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
	{
		map_coord = coord_to_map(ray);
		if (map_coord.y >= 1)
			map_coord.y = map_coord.y - 1;
		// printf("coordtomap1, x = %d, y = %d\n", (int) map_coord.x, (int) map_coord.y);
		if (map[(int) map_coord.x][(int) map_coord.y] == '1') // dans quel sens est cette map ?
		{
			printf("hor 1 trouve pour %d, %d\n", (int) map_coord.x, (int) map_coord.y);
			return (wall_distance(player, ray));
		}
		ray.y = ray.y - (wall_size);
		// printf("rayy = %f\n", ray.y);
		ray.x = ray.x - (wall_size) * tan(angle); // le signe changera selon le cote
		// printf("rayx = %f\n", ray.x);
	}
	printf("hor error\n");
	return (wall_distance(player, ray));
}

double	ray_casting_vertical(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d ray;
	t_2d map_coord;

	ray.x = player.x - (wall_size)/2;
	ray.y = player.y - (wall_size)/(2 * tan(angle));
	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
	{
		map_coord = coord_to_map(ray);
		printf("coordtomapvert, x = %f, y = %f\n", map_coord.x, map_coord.y);
		if (map_coord.x >= 1)
			map_coord.x = map_coord.x - 1;
		if (map[(int) map_coord.x][(int) map_coord.y] == '1') // dans quel sens est cette map ?
		{
			printf("vert 1 trouve pour %d, %d\n", (int) map_coord.x, (int) map_coord.y);
			return (wall_distance(player, ray));
		}
		ray.x = ray.x - (wall_size);
		// printf("rayy = %f\n", ray.y);
		ray.y = ray.y - (wall_size) / tan(angle); // le signe changera selon le cote
		// printf("rayx = %f\n", ray.x);
	}
	printf("vert error\n");
	return (wall_distance(player, ray));
}

// deuxieme moitie de l'ecran
double	ray_casting_horizontal2(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d ray;
	t_2d map_coord;

	ray.y = player.y - (wall_size)/2;
	ray.x = player.x + tan(angle) * (wall_size)/2;
	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
	{
		map_coord = coord_to_map(ray);
		// printf("coordtomap1, x = %d, y = %d\n", (int) map_coord.x, (int) map_coord.y);
		if (map[(int) map_coord.y][(int) map_coord.x] == '1') // dans quel sens est cette map ?
		{
			// printf("1 trouve pour %d, %d\n", (int) map_coord.x, (int) map_coord.y);
			return (wall_distance(player, ray));
		}
		ray.y = ray.y - (wall_size);
		// printf("rayy = %f\n", ray.y);
		ray.x = ray.x + (wall_size) * tan(angle); // le signe changera selon le cote
		// printf("rayx = %f\n", ray.x);
	}
	// printf("error\n");
	return (wall_distance(player, ray));
}
double	ray_casting_vertical2(double angle, char **map, t_2d player, int mapx, int mapy)
{
	t_2d ray;
	t_2d map_coord;

	ray.x = player.x + (wall_size)/2;
	ray.y = player.y + (wall_size)/(2 * tan(angle));
	while (0 <= ray.x && ray.x <= mapx && 0 <= ray.y && ray.y <= mapy)
	{
		map_coord = coord_to_map(ray);
		// printf("coordtomap1, x = %d, y = %d\n", (int) map_coord.x, (int) map_coord.y);
		if (map[(int) map_coord.x][(int) map_coord.y] == '1') // dans quel sens est cette map ?
		{
			printf("1 trouve pour %d, %d\n", (int) map_coord.x, (int) map_coord.y);
			return (wall_distance(player, ray));
		}
		ray.x = ray.x + (wall_size);
		// printf("rayy = %f\n", ray.y);
		ray.y = ray.y + (wall_size) / tan(angle); // le signe changera selon le cote
		// printf("rayx = %f\n", ray.x);
	}
	printf("error\n");
	return (wall_distance(player, ray));
}

double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy)
{
	return (ft_min(ray_casting_horizontal(angle, map, player, mapx, mapy), ray_casting_vertical(angle, map, player, mapx, mapy)));
}

double	ray_casting2(double angle, char **map, t_2d player, int mapx, int mapy)
{
	return (ft_min(ray_casting_horizontal2(angle, map, player, mapx, mapy), ray_casting_vertical2(angle, map, player, mapx, mapy)));
}
