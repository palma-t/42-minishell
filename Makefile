NAME        = minishell
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g -g3
INCLUDES    = -Iinclude
LIBFT_DIR   = libft
LIBFT       = $(LIBFT_DIR)/libft.a

SRCS_DIR    = srcs
OBJS_DIR    = objs

# Find all .c files recursively in srcs/
SOURCES := $(shell find $(SRCS_DIR) -name "*.c")

# Convert srcs/path/file.c → objs/path/file.o
OBJECTS := $(patsubst $(SRCS_DIR)/%.c,$(OBJS_DIR)/%.o,$(SOURCES))

all: $(NAME)

$(NAME): $(OBJECTS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJECTS) $(LIBFT) -lreadline -o $(NAME)

# Compile rule (creates subdirs automatically)
$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

clean:
	make -C $(LIBFT_DIR) clean
	rm -rf $(OBJS_DIR)

fclean: clean
	make -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

valgrind: all
	valgrind --show-leak-kinds=all --leak-check=full --track-fds=yes --trace-children=yes --suppressions=readline.supp ./minishell 

.PHONY: all clean fclean re

#readline.supp
#{
#   ignore_libreadline_leaks
#   Memcheck:Leak
#   ...
#   obj:*/libreadline.so.*
#}
