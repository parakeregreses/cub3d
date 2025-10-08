/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/10/08 13:11:30 by jlaine-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "MLX42.h"
# include <stdio.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/time.h>
# include <stdlib.h>
# include <math.h>
# include "libft.h"

// ============================ ASSETS ===============================

# define WINDOWX 2000
# define WINDOWY 1700
# define VERTICAL 1
# define HORIZONTAL 0

# define LEFT 1
# define RIGHT 2
# define FRONT 3

# define wall_size WINDOWX/2
# define OMEGA 90
// # define screen_distance WINDOWX/(2 * tan(ft_rad(OMEGA/2)))
// # define screen_distance 100
# define M_PI	3.14159265358979323846

// ====== STRUCTURES ====== //

typedef struct	s_data
{
	char	*north;
	char	*south;
	char	*east;
	char	*west;
	int		*floor;
	int		*ceiling;
	char	**map;
	int		mapx;
	int		mapy;
}				t_data;

typedef struct s_list2d
{
	double	x;
	double	y;
}					t_2d;

/*DISPLAY*/
void	print_cub3d();
void	ft_hook(void *param);

/*IMAGE*/
void	colorpixel(mlx_image_t *img, int x, int y, unsigned int clr);

/* RAY CASTING */
t_2d	coord_to_map(t_2d coord);
double	ray_casting(double angle, char **map, t_2d player, int mapx, int mapy);
double	ray_casting2(double angle, char **map, t_2d player, int mapx, int mapy);

/*CALCULUS*/
double	**calcul(t_2d player, char **map, int mapx, int mapy);
void	draw_x(int x, int height, int clr, mlx_image_t	*img);
double	perceived_height(double wall_distance);
t_2d	map_to_coord(int x, int y, int mode);
double	wall_distance(t_2d player, t_2d wall);
double	**fill_tab(double **h, int xscreen, t_2d wall, t_2d player, int direction, int wall_ortho_distance);


/* UTILS */
double	ft_rad(double angle);
double	ft_deg(double angle);

void	draw_wall(mlx_image_t *img);
double	**test(t_2d player, int wall_ortho_distance);

#endif
