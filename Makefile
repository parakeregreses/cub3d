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
		execution/launch_window.c\
		execution/set_player.c\
		parsing/error_message.c\
		parsing/map_validation.c\
		parsing/rule_validation.c\
		parsing/rule_validation_utils.c\
		parsing/token_utils.c\
		parsing/load_elements.c\
		parsing/load_elements_color.c\
		parsing/map_validation_bfs.c\
		parsing/map_validation_util.c\
		parsing/map_validation_error.c\
		parsing/parse_line.c\
		parsing/process_line.c\
		parsing/texture_payload.c\
		parsing/map_validation_line.c\
		parsing/map_validation_line_util.c\
		parsing/map_grid_alloc.c\
		parsing/map_grid_pad.c\

# SRCS = execution/texture.c 

SRCDIRS = execution parsing
OBJDIR = obj
INC_DIR = includes

OBJS = $(addprefix $(OBJDIR)/,$(notdir $(SRCS:.c=.o)))

vpath %.c $(SRCDIRS)

INCLUDE = includes

NAME = cub3D

LIBRARY = libft/libft.a\
MLX42/libmlx42.a\

LIBDIR = -C libft

MAKELIB = make $(LIBDIR)

CC = cc

FLAGS = -Wall -Wextra -Werror -g -I$(INCLUDE)

ADDFLAGS =  -ldl -lglfw -pthread -lm

all : $(NAME)

bonus : $(NAME)

$(OBJDIR)/%.o: %.c $(INC_DIR)/cub3d.h
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c -o $@ $<

$(NAME) : $(LIBRARY) $(OBJS)
	$(CC) $(FLAGS) $(OBJS) $(LIBRARY) $(ADDFLAGS) -o $(NAME)

$(LIBRARY) :
	$(MAKELIB)

clean :
	rm -rf $(OBJDIR)
	make clean $(LIBDIR)

fclean : clean
	rm -rf $(NAME)
	make fclean $(LIBDIR)

re : fclean all

.PHONY: all bonus clean fclean re
