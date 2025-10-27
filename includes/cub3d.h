/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/10/27 22:36:09 by jlaine-b         ###   ########.fr       */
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

# define WINDOWX 2280
# define WINDOWY 1800
# define VERTICAL 1
# define HORIZONTAL 0

# define LEFT 1
# define RIGHT 2
# define FRONT 3

# define wall_size WINDOWX/2
# define OMEGA M_PI/2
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

typedef struct	s_heights
{
	double	angle;
	double	h;
	double	x;
	double	y;
	int		direction;
}			t_heights;

typedef struct	s_texture
{
	mlx_texture_t	*W;
	mlx_texture_t	*N;
	mlx_texture_t	*S;
	mlx_texture_t	*E;
}				t_texture;

typedef struct	s_param
{
	char			**map;
	t_player		player;
	mlx_t			*mlx;
	t_heights		*h;
	double			inv_distance;
	mlx_image_t		*img;
	t_texture		*textures;
	mlx_texture_t	*texture;
	int				floor;
	int				ceiling;
	int				mapx;
	int				mapy;
}					t_param;

/*DISPLAY*/
void	ft_hook_keys(void *param);
void	ft_hook_w(t_param *param, double buffer, int speed);
void	ft_hook_s(t_param *param, double buffer, int speed);
void	ft_hook_a(t_param *param, double buffer, int speed);
void	ft_hook_d(t_param *param, double buffer, int speed);
void	launch_window(t_param param);

/*IMAGE*/
void		colorpixel(mlx_image_t *img, int x, int y, unsigned int clr);
t_texture	*load_textures(t_data initial_data);
void		printcub3d(void *param1);

/* RAY CASTING */
t_2d	coord_to_map(t_2d coord);
t_2d	coord_to_map2(double x, double y);
void	ray_casting(t_heights **h, double angle, t_param *param, int x);

/*CALCULUS*/
t_heights	*calcul(t_param *param, double look, t_heights *h);
void	draw_x(int x, double height, t_param *param, t_2d text_pos);
double	height(double wall_distance);
t_2d	map_to_coord(int x, int y, int mode);
double	wall_distance(t_2d player, t_2d wall);


/* UTILS */
double	ft_rad(double angle);
double	ft_deg(double angle);

#endif
