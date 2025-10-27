SRCS = 	execution/draw_x.c\
		execution/color_pixel.c\
		execution/perceived_height.c\
		execution/wall_distance.c\
		execution/map_to_coord.c\
		execution/ft_rad.c\
		execution/coord_to_map.c\
		execution/calcul.c\
		execution/ray_casting.c\
		execution/main.c\
		execution/hooks.c\
		execution/hook_moves.c\
		execution/printcub3d.c\
		execution/textures.c\
		execution/launch_window.c\

# SRCS = execution/texture.c 

OBJS = $(SRCS:.c=.o)

INCLUDE = includes

NAME = cub3d

LIBRARY = libft/libft.a\
MLX42/libmlx42.a\

LIBDIR = -C libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror -I$(INCLUDE)

ADDFLAGS =  -ldl -lglfw -pthread -lm

all : $(NAME)

bonus : $(NAME)

.c.o:
	$(CC) $(FLAGS) -c $< -o $(<:.c=.o)

$(NAME) : $(LIBRARY) $(OBJS)
	$(CC) $(FLAGS) $(OBJS) $(ADDFLAGS) $(LIBRARY) -o $(NAME)

$(LIBRARY) :
	$(MAKELIB)

clean :
	rm -rf $(OBJS)
	make clean $(LIBDIR)

fclean : clean
	rm -rf $(NAME)
	make fclean $(LIBDIR)

re : fclean all

.PHONY: all clean fclean re
