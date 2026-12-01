NAME                = miniRT

CC                  = cc
CFLAGS              = -Wall -Wextra -Werror
RM                  = rm -f
MKDIR_P             = mkdir -p

INCDIR              = include
OBJDIR              = obj
LIBFT_DIR           = libs/libft
LIBFT               = $(LIBFT_DIR)/libft.a

MLX_DIR             = libs/MLX42
MLX                 = $(MLX_DIR)/build/libmlx42.a
MLX_FLAGS           = $(MLX) -lglfw \
                      -framework Cocoa -framework OpenGL -framework IOKit

MLX_FLAGS           = $(MLX) -ldl -lglfw -pthread

INCLUDES            = -I$(INCDIR) -I$(LIBFT_DIR) -I$(MLX_DIR)/include/MLX42
LIBS                = $(MLX_FLAGS) -lm

	PARSING_FILES = 	src/parsing/dispatch.c \
						src/parsing/file_reader.c \
						src/parsing/ft_atod.c \
						src/parsing/parsing_elements.c \
						src/parsing/parsing_objects.c \
						src/parsing/parsing_scene.c \
						src/parsing/parsing_values.c \
						src/parsing/split_advanced.c \
						src/parsing/tokenizer.c \
						src/parsing/utils_objects.c \
						src/parsing/utils.c

VECTOR_FILES = 			src/vector/v_ops.c \
                		src/vector/v_utils.c \
						src/vector/v_valid.c

RAY_FILES = 			src/ray/r_data.c \
                		src/ray/r_ray.c

INTERSECTION_FILES = 	src/intersection/i_cylinder_ends_utils.c \
						src/intersection/i_cylinder_ends.c \
						src/intersection/i_cylinder_wall_utils.c \
						src/intersection/i_cylinder_wall.c \
						src/intersection/i_cylinder.c \
						src/intersection/i_intersection.c \
						src/intersection/i_plane_utils.c \
                      	src/intersection/i_plane.c \
                      	src/intersection/i_sphere_utils.c \
                      	src/intersection/i_sphere.c \
                      	src/intersection/i_utils.c

LIGHTING_FILES =		src/lighting/l_ambient.c \
                		src/lighting/l_color.c \
                    	src/lighting/l_cy_normals.c \
						src/lighting/l_diffuse.c \
						src/lighting/l_normals.c \
						src/lighting/l_shadow.c \
                    	src/lighting/l_utils.c

WINDOW_FILES = 			src/window/init_and_close.c \
                		src/window/hooks.c

SRCS                = src/main.c \
                      $(PARSING_FILES) \
                      $(VECTOR_FILES) \
                      $(RAY_FILES) \
                      $(INTERSECTION_FILES) \
                      $(LIGHTING_FILES) \
                      $(WINDOW_FILES)

OBJS                = $(SRCS:%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)
	@echo "$(NAME) built"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	@cmake -S $(MLX_DIR) -B $(MLX_DIR)/build
	@cmake --build $(MLX_DIR)/build -j4

$(OBJDIR)/%.o: %.c $(INCDIR)/minirt.h
	@$(MKDIR_P) $(@D)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJDIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(RM) -r $(MLX_DIR)/build

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

bonus: all

.PHONY: all clean fclean re bonus

# NAME                = miniRT

# CC                  = cc
# CFLAGS              = -Wall -Wextra -Werror
# RM                  = rm -f
# MKDIR_P             = mkdir -p

# INCDIR              = include
# OBJDIR              = obj
# LIBFT_DIR           = libs/libft
# MLX_DIR             = libs/MLX42

# LIBFT               = $(LIBFT_DIR)/libft.a
# MLX                 = $(MLX_DIR)/libmlx.a

# INCLUDES            = -I$(INCDIR) -I$(LIBFT_DIR) -I$(MLX_DIR)
# LIBS				= -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit -lm

# SRCS                = src/parsing/dispatch.c \
# 					src/parsing/file_reader.c \
# 					src/parsing/ft_atod.c \
# 					src/parsing/parsing_elements.c \
# 					src/parsing/parsing_objects.c \
# 					src/parsing/parsing_scene.c \
# 					src/parsing/parsing_values.c \
# 					src/parsing/split_advanced.c \
# 					src/parsing/tokenizer.c \
# 					src/parsing/utils_objects.c \
# 					src/parsing/utils.c \
# 					src/window/init_and_close.c \
# 					src/window/hooks.c \
# 					src/main.c \
# 					src/vector/v_ops.c \
# 					src/vector/v_utils.c

# OBJS                = $(SRCS:%.c=$(OBJDIR)/%.o)

# all: $(NAME)

# $(NAME): $(OBJS) $(LIBFT) $(MLX)
# 	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

# $(LIBFT):
# 	@$(MAKE) -C $(LIBFT_DIR)

# $(MLX):
# 	@$(MAKE) -C $(MLX_DIR)

# $(OBJDIR)/%.o: %.c
# 	@$(MKDIR_P) $(@D)
# 	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# clean:
# 	@$(RM) -r $(OBJDIR)
# 	@$(MAKE) -C $(LIBFT_DIR) clean

# fclean: clean
# 	@$(RM) $(NAME)
# 	@$(MAKE) -C $(LIBFT_DIR) fclean

# re: fclean all

# .PHONY: all clean fclean re
