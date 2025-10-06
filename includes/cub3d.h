/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/10/06 12:41:55 by jlaine-b         ###   ########.fr       */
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

# define NORTH 'N'
# define SOUTH 'S'
# define EAST 'E'
# define WEST 'W'
# define FLOOR '0'
# define WALL '1'

# define WINDOWX 3000
# define WINDOWY 1700
# define VERTICAL 1
# define HORIZONTAL 0

# define wall_height WINDOWX/2
# define screen_distance 1000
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
	int		len;
	int		large;
}				t_data;

typedef struct	s_game
{
	void		*mlxptr;
}				t_game;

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

/*CALCULUS*/
void	draw_x(int x, int height, int clr, mlx_image_t	*img);
double	perceived_height(double wall_distance);
t_2d	map_to_coord(int x, int y);
double	wall_distance(t_2d player, t_2d wall);
int		fill_tab(double ***h, int xscreen, t_2d wall, t_2d player, int direction, int wall_ortho_distance);


/* UTILS */
double	ft_rad(double angle);

void	draw_wall(mlx_image_t *img);
double	**test(t_2d player, int wall_ortho_distance);

#endif
