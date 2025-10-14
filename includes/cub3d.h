/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/10/14 15:54:45 by jlaine-b         ###   ########.fr       */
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
# define OMEGA M_PI/2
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

typedef struct	s_player
{
	t_2d	position;
	double	angle;
}			t_player;

typedef struct	s_param
{
	char		**map;
	t_player	player;
	mlx_t		*mlx;
	double		**h;
	double		inv_distance;
	mlx_image_t	*img;
}				t_param;

/*DISPLAY*/
void	ft_hook_keys(void *param);

/*IMAGE*/
void	colorpixel(mlx_image_t *img, int x, int y, unsigned int clr);
// int		texture(mlx_t *mlx, int x, int y);
void	printcub3d(void *param1);

/* RAY CASTING */
t_2d	coord_to_map(t_2d coord);
t_2d	coord_to_map2(double x, double y);
void	ray_casting(double ***h, double angle, char **map, t_2d player, int mapx, int mapy, int x);

/*CALCULUS*/
double	**calcul(t_2d player, char **map, int mapx, int mapy, double look, double inv_distance, double **h);
void	draw_x(int x, int height, int clr, mlx_image_t	*img, mlx_t *mlx, t_2d text_pos, mlx_texture_t *texture);
double	height(double wall_distance);
t_2d	map_to_coord(int x, int y, int mode);
double	wall_distance(t_2d player, t_2d wall);


/* UTILS */
double	ft_rad(double angle);
double	ft_deg(double angle);

#endif
