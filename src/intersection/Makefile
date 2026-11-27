NAME                = test_intersection
CC                  = cc
CFLAGS              = -Wall -Wextra -Werror
RM                  = rm -f
MKDIR_P             = mkdir -p

MAKEFILE_DIR        := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
PROJECT_ROOT        := $(abspath $(MAKEFILE_DIR)/../..)
INCDIR              = ../../include
OBJDIR              = ./obj
LIBFT_DIR           = ../../libs/libft
LIBFT               = $(LIBFT_DIR)/libft.a
# MLX42
MLX_PATH            = $(PROJECT_ROOT)/libs/MLX42
MLX_LIB = $(MLX_PATH)/build/libmlx42.a -ldl -lglfw -pthread -lm
INCLUDES            = -I$(INCDIR) -I$(LIBFT_DIR)
LIBS                = -lm

SRCS                = i_test/test_utils.c i_test/test_sphere.c \
						i_intersection.c \
						i_utils.c \
						i_sphere.c \
						i_sphere_utils.c \
						../../src/parsing/dispatch.c \
						../../src/parsing/file_reader.c \
						../../src/parsing/ft_atod.c \
						../../src/parsing/parsing_elements.c \
						../../src/parsing/parsing_objects.c \
						../../src/parsing/parsing_scene.c \
						../../src/parsing/parsing_values.c \
						../../src/parsing/split_advanced.c \
						../../src/parsing/tokenizer.c \
						../../src/parsing/utils_objects.c \
						../../src/parsing/utils.c \
						../../src/vector/v_ops.c \
						../../src/vector/v_utils.c \
						../../src/ray/r_data.c \
						../../src/ray/r_ray.c

OBJS                = $(SRCS:%.c=$(OBJDIR)/%.o)

all: libmlx $(LIBFT) $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(MLX_LIB) $(LIBS) -o $(NAME)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

# compiling MLX42
libmlx:
	@cmake -S $(MLX_PATH) -B $(MLX_PATH)/build
	@cmake --build $(MLX_PATH)/build -j4

$(OBJDIR)/%.o: %.c
	@$(MKDIR_P) $(@D)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJDIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(RM) -r $(MLX_PATH)/build
	@$(RM) -r ../../src/src

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
