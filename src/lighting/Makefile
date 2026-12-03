NAME                = test_lighting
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

PARSER_FILES		= ../../src/parsing/dispatch.c \
						../../src/parsing/file_reader.c \
						../../src/parsing/ft_atod.c \
						../../src/parsing/parsing_elements.c \
						../../src/parsing/parsing_objects.c \
						../../src/parsing/parsing_scene.c \
						../../src/parsing/parsing_values.c \
						../../src/parsing/split_advanced.c \
						../../src/parsing/tokenizer.c \
						../../src/parsing/utils_objects.c \
						../../src/parsing/utils.c
VECTOR_FILES		= ../../src/vector/v_ops.c \
						../../src/vector/v_utils.c \
						../../src/vector/v_valid.c
RAY_FILES			= ../../src/ray/r_data.c \
						../../src/ray/r_ray.c \
						../../src/ray/r_camera.c \
						../../src/ray/r_utils.c
INTERSECTION_FILES	= ../../src/intersection/i_intersection.c \
						../../src/intersection/i_utils.c \
						../../src/intersection/i_sphere.c \
						../../src/intersection/i_sphere_utils.c \
						../../src/intersection/i_plane.c \
						../../src/intersection/i_plane_utils.c \
						../../src/intersection/i_cylinder_wall_utils.c \
						../../src/intersection/i_cylinder_wall.c \
						../../src/intersection/i_cylinder_ends_utils.c \
						../../src/intersection/i_cylinder_ends.c \
						../../src/intersection/i_cylinder.c

LIGHTING_FILES		= l_utils.c \
						l_ambient.c l_diffuse.c \
						l_color.c l_shadow.c \
						l_normals.c l_cy_normals.c

LIGHT_TEST_FILES	= l_test/test.c

SRCS                = l_test/test_utils.c \
						$(PARSER_FILES) \
						$(VECTOR_FILES) \
						$(RAY_FILES) \
						$(LIGHTING_FILES) \
						$(INTERSECTION_FILES) \
						$(LIGHT_TEST_FILES)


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
