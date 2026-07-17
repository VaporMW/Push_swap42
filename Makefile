NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -Iincludes

SRCS		= src/main.c \
			  src/init.c \
			  src/error.c \
			  src/free.c \
			  stack/stack_create.c \
			  stack/stack_utils.c \
			  operations/push.c \
			  operations/swap.c \
			  operations/rotate.c \
			  operations/reverse_rotate.c \
			  parsing/parse_args.c \
			  parsing/validate_args.c \
			  parsing/check_duplicates.c \
			  utils/ft_atol_safe.c \
			  utils/utils.c \
			  sort/sort_small.c \
			  sort/sort_simple.c \
			  sort/sort_medium.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
