NAME                = test_vector

CC                  = cc
CFLAGS              = -Wall -Wextra -Werror
RM                  = rm -f
MKDIR_P             = mkdir -p

INCDIR              = ../../include
OBJDIR              = ./obj
LIBFT_DIR           = ../../libs/libft
LIBFT               = $(LIBFT_DIR)/libft.a
INCLUDES            = -I$(INCDIR) -I$(LIBFT_DIR)
LIBS                = -lm

# PARSER_FILES		= ../../src/parsing/dispatch.c \
# 						../../src/parsing/file_reader.c \
# 						../../src/parsing/ft_atod.c \
# 						../../src/parsing/parsing_elements.c \
# 						../../src/parsing/parsing_objects.c \
# 						../../src/parsing/parsing_scene.c \
# 						../../src/parsing/parsing_values.c \
# 						../../src/parsing/split_advanced.c \
# 						../../src/parsing/tokenizer.c \
# 						../../src/parsing/utils_objects.c \
# 						../../src/parsing/utils.c
VECTOR_FILES		= v_ops.c v_valid.c v_utils.c

# RAY_FILES			= ../../src/ray/r_data.c \
# 						../../src/ray/r_ray.c \
# 						../../src/ray/r_camera.c \
# 						../../src/ray/r_utils.c

VECTOR_TEST_OPS   = v_test/test_vec_ops.c
VECTOR_TEST_UTILS   = v_test/test_vec_utils.c

SRCS                =  $(VECTOR_TEST_UTILS) \
						$(VECTOR_FILES) \


OBJS                = $(SRCS:%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(OBJDIR)/%.o: %.c
	@$(MKDIR_P) $(@D)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@$(RM) -r $(OBJDIR)
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(RM) -r ../../src/src

fclean: clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
