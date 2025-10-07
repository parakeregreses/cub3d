SRCS = 	execution/main.c\
		execution/print_cub3d.c\
		execution/draw_x.c\
		execution/perceived_height.c\
		execution/color_pixel.c\
		execution/wall_distance.c\
		execution/map_to_coord.c\
		execution/calcul_img.c\
		execution/ft_rad.c\
		execution/error.c\
		execution/map_validation.c\
		execution/rule_validation.c\
		execution/token_utils.c\

SRCDIR = execution
OBJDIR = obj
INC_DIR = includes

OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

INCLUDE = includes

NAME = cub3D

LIBRARY = libft/libft.a\
MLX42/libmlx42.a\

LIBDIR = -C libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror -I$(INCLUDE)

ADDFLAGS =  -ldl -lglfw -pthread -lm

all : $(NAME)

bonus : $(NAME)

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(INC_DIR)/*.h
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c -o $@ $<

$(NAME) : $(LIBRARY) $(OBJS)
	$(CC) $(FLAGS) $(OBJS) $(ADDFLAGS) $(LIBRARY) -o $(NAME)

$(LIBRARY) :
	$(MAKELIB)

clean :
	rm -rf $(OBJDIR)
	make clean $(LIBDIR)

fclean : clean
	rm -rf $(NAME)
	make fclean $(LIBDIR)

re : fclean all

.PHONY: all clean fclean re
