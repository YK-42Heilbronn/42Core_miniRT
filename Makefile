NAME                = miniRT

CC                  = cc
CFLAGS              = -Wall -Wextra -Werror
RM                  = rm -f
MKDIR_P             = mkdir -p

INCDIR              = include
OBJDIR              = obj
LIBFT_DIR           = libs/libft
MLX_DIR             = libs/mlx

LIBFT               = $(LIBFT_DIR)/libft.a
MLX                 = $(MLX_DIR)/libmlx.a

INCLUDES            = -I$(INCDIR) -I$(LIBFT_DIR) -I$(MLX_DIR)
LIBS				= -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit -lm

SRCS                = src/parsing/dispatch.c \
					src/parsing/file_reader.c \
					src/parsing/ft_atod.c \
					src/parsing/parsing_elements.c \
					src/parsing/parsing_objects.c \
					src/parsing/parsing_scene.c \
					src/parsing/parsing_values.c \
					src/parsing/split_advanced.c \
					src/parsing/tokenizer.c \
					src/parsing/utils_objects.c \
					src/parsing/utils.c \
					src/window/init_and_close.c \
					src/window/hooks.c \
					src/main.c \
					src/vector/v_ops.c \
					src/vector/v_utils.c

OBJS                = $(SRCS:%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	@$(MAKE) -C $(MLX_DIR)

$(OBJDIR)/%.o: %.c
	@$(MKDIR_P) $(@D)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJDIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
