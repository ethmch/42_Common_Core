NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I.
LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a
SRC			= main.c utils/parser.c utils/create_stack.c utils/push_swap_utils.c \
			  operations/push.c operations/swap.c operations/rotate.c operations/reverse_rotate.c \
			  algos/simple.c algos/medium.c algos/complex.c algos/adaptive.c \
			  utils/bench.c
OBJS		= $(SRC:.c=.o)
HEADERS		= push_swap.h $(LIBFT_DIR)/libft.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
