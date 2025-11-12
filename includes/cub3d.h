/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: quclaque <quclaque@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 15:21:42 by liulm             #+#    #+#             */
/*   Updated: 2025/11/12 10:01:37 by quclaque         ###   ########.fr       */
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
# include <limits.h>
# include "libft.h"

// ============================ ASSETS ===============================

# define WINDOWX 2000
# define WINDOWY 1000
# define VERTICAL 1
# define HORIZONTAL 0

# define LEFT 1
# define RIGHT 2
# define FRONT 3

# define WALL_SIZE 1000 //WINDOWX/2
# define OMEGA 1.57079632679489655800 //M_PI/2
# ifndef M_PI
#  define M_PI	3.14159265358979323846
# endif

# define TOKEN_NO 0
# define TOKEN_SO 1
# define TOKEN_WE 2
# define TOKEN_EA 3
# define TOKEN_F  4
# define TOKEN_C  5
# define TOKEN_COUNT 6

# define MAP_MAX_WIDTH 100
# define MAP_MAX_HEIGHT 100

// ====== ENUM ====== //

enum e_error
{
	ERR_NO_PATH,
	ERR_SO_PATH,
	ERR_WE_PATH,
	ERR_EA_PATH,
	ERR_F_COLOR,
	ERR_C_COLOR,
	ERR_MALLOC_FAIL,
	ERR_INVALID_MAP_CHAR,
	ERR_MAP_NOT_CLOSED,
	ERR_PLAYER_MISSING,
	ERR_PLAYER_MULTIPLE,
	ERR_MAP_DISCONNECTED,
	ERR_INVALID_MAP,
	ERR_FILE_OPEN,
	ERR_NO_FILE_PROVIDED,
	ERR_BAD_EXTENSION,
	ERR_TRAILING_CHAR,
	ERR_MAX_WIDTH,
	ERR_MAX_HEIGHT,
	ERR_MISSING_ELEMENT,
	ERR_COUNT,
	ERR_INVALID_CHAR_ELEM,
};

enum e_line_kind
{
	LINE_KIND_BLANK,
	LINE_KIND_TOKEN,
	LINE_KIND_MAP,
	LINE_KIND_UNKNOWN
};

// ====== STRUCTURES ====== //

typedef struct s_data
{
	char	*north;
	char	*south;
	char	*east;
	char	*west;
	int		*floor;
	int		*ceiling;
	size_t	mapx;
	size_t	mapy;
}				t_data;

typedef struct s_list2d
{
	double	x;
	double	y;
}					t_2d;

typedef struct s_player
{
	t_2d	position;
	double	angle;
}			t_player;

typedef struct s_heights
{
	double	angle;
	double	h;
	double	x;
	double	y;
	int		direction;
}			t_heights;

typedef struct s_texture
{
	mlx_texture_t	*w;
	mlx_texture_t	*n;
	mlx_texture_t	*s;
	mlx_texture_t	*e;
}				t_texture;

typedef struct s_param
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
	size_t			mapx;
	size_t			mapy;
}					t_param;

typedef struct s_queue_node
{
	size_t	x;
	size_t	y;
}	t_queue_node;

typedef struct s_map_size
{
	size_t	width;
	size_t	height;
}	t_map_size;

typedef struct s_bfs_data
{
	unsigned char	*visited;
	t_queue_node	*queue;
	size_t			head;
	size_t			tail;
	size_t			width;
	size_t			height;
	int				fd;
}	t_bfs_data;

typedef struct s_grid_params
{
	size_t	width;
	int		*player_count;
}	t_grid_params;

struct s_rule
{
	const char		*token;
	void			(*validator)(const char *, enum e_error, int fd);
	enum e_error	error;
	int				index;
	int				fd;
};

typedef struct s_token_report
{
	const char	*missing[6];
	const char	*duplicates[6];
	size_t		missing_count;
	size_t		duplicate_count;
}	t_token_report;

typedef struct s_error_map
{
	enum e_error	code;
	const char		*message;
}	t_error_map;

/*DISPLAY*/
void				ft_hook_keys(void *param);
void				ft_hook_w(t_param *param, double buffer, int speed);
void				ft_hook_s(t_param *param, double buffer, int speed);
void				ft_hook_a(t_param *param, double buffer, int speed);
void				ft_hook_d(t_param *param, double buffer, int speed);
void				launch_window(t_param param);

/*IMAGE*/
void				colorpixel(mlx_image_t *img, int x, int y,
						unsigned int clr);
t_texture			*load_elements(char *map_file, t_param *param);
void				printcub3d(void *param1);

/* RAY CASTING */
t_2d				coord_to_map(t_2d coord);
t_2d				coord_to_map2(double x, double y);
void				ray_casting(t_heights **h, double angle,
						t_param *param, int x);

/*CALCULUS*/
t_heights			*calcul(t_param *param, double look, t_heights *h);
void				draw_x(int x, double height, t_param *param, t_2d text_pos);
double				height(double wall_distance);
t_2d				map_to_coord(int x, int y, int mode);
double				wall_distance(t_2d player, t_2d wall);

/* UTILS */
double				ft_rad(double angle);
double				ft_deg(double angle);

/* PARSING */
void				set_player(char **map, t_player *player);
int					check_valid_map_name(char *str);
char				**check_valid_map(int fd, size_t *map_width,
						size_t *map_height);
const char			*skip_space(const char *str);
const char			*match_token(const char *line, const char *token);
int					check_required_elements(const char *map_file);
int					handle_color_line(char *line, t_param *param);
void				trim_newline(char *payload);
int					is_player_char(char c);
int					is_walkable(char c);
int					is_valid_map_char(char c);
int					is_map_cell(char c);
int					is_line_blank(const char *line);
void				validate_map_connected(char **grid, size_t width,
						size_t height, int fd);
void				ensure_required(const int seen[],
						const struct s_rule rules[], size_t rule_count, int fd);
void				parse_lines(int fd, int seen[], struct s_rule rules[]);
enum e_line_kind	process_line(char *line, int seen[],
						const struct s_rule rules[], size_t rule_count);
void				validate_texture_payload(const char *pay,
						enum e_error err, int fd);
char				**collect_map_lines(int fd);
void				validate_line_characters(const char *line, int fd);
void				trim_line_end(char *line);
char				**alloc_grid_or_exit(char **lines, size_t height, int fd);
void				fill_grid_rows(char **grid, char **lines,
						const t_grid_params *params, int fd);
size_t				get_max_width(char **lines);
void				strip_uniform_leading_padding(char **lines);

/* ERROR HANDLING */
void				exit_message(enum e_error error);
void				exit_message_with_fd(enum e_error error, int fd);
void				abort_with_grid_error(char **grid, enum e_error error,
						int fd);
void				exit_with_size_error(int fd, char ***lines, char **line,
						enum e_error error);

#endif
