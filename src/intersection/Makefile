NAME                = test_intersection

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

SRCS                = i_test/test_utils.c i_test/test.c i_inter.c\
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
