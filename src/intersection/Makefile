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
LIGHTING_FILES		= ../../src/lighting/l_utils.c \
					  ../../src/lighting/l_ambient.c \
					  ../../src/lighting/l_diffuse.c \
					  ../../src/lighting/l_color.c \
					  ../../src/lighting/l_shadow.c \
					  ../../src/lighting/l_normals.c \
					  ../../src/lighting/l_cy_normals.c
INTERSECTION_FILES	= i_intersection.c \
						i_utils.c \
						i_sphere.c \
						i_sphere_utils.c \
						i_plane.c \
						i_plane_utils.c \
						i_cylinder_wall_utils.c \
						i_cylinder_wall.c \
						i_cylinder_ends_utils.c \
						i_cylinder_ends.c \
						i_cylinder.c

SP_TEST_FILES		= i_test/sphere/test_sphere.c
SP_RT_TEST_FILES	= i_test/sphere/test_sphere_rtFile.c
SP_RIGHT_EDGE_RAY	= i_test/sphere/test_right_edge_ray_dir.c
SP_TERMINAL			= i_test/sphere/test_sphere_on_terminal.c
SP_DEBUG_FILE		= i_test/sphere/test_sphere_debug.c

PL_TEST_FILES	 	= i_test/plane/test_plane.c
PL_TERMINAL			= i_test/plane/test_plane_on_terminal.c

CY_TEST_FILES		= i_test/cylinder/test_cylinder.c

MLX_TEST_FILES		= i_test/test_mlx.c

OBJECTS_TEST_FILE	= i_test/test_t_objects.c

SRCS                = i_test/test_utils.c \
						$(PARSER_FILES) \
						$(VECTOR_FILES) \
						$(RAY_FILES) \
						$(LIGHTING_FILES) \
						$(INTERSECTION_FILES) \
						$(MLX_TEST_FILES)
# 						$(SP_TERMINAL)
# 						$(SP_RIGHT_EDGE_RAY)
# 						$(SP_RT_TEST_FILES)
# 						$(SP_TEST_FILES)
# 						$(SP_DEBUG_FILE)
# 						$(PL_TEST_FILES)
# 						$(PL_TERMINAL)
# 						$(MLX_TEST_FILES)
# 						$(CY_TEST_FILES)
# 						$(OBJECTS_TEST_FILE)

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
