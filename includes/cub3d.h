/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlaine-b <jlaine-b@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/09/16 14:16:50 by jlaine-b         ###   ########.fr       */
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

# define wall_height WINDOWX/2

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
	int	x;
	int	y;
}					t_2d;

void	print_cub3d();
void	draw_wall(mlx_image_t *img);
void	ft_hook(void *param);
void	draw_wall_x(int x, int height, int clr, mlx_image_t	*img);

#endif
