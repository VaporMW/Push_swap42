CC = cc

CFLAGS = -Wall -Wextra -Werror -I./includes

RM = rm -f

NAME = push_swap

BONUS_NAME = checker

HEADERS = includes/push_swap.h

BONUS_HEADERS = includes/push_swap.h includes/checker_bonus.h

COMMON = srcs/sort/sort_init.c \
        srcs/sort/sort_small.c \
        srcs/sort/sort_insertion.c \
        srcs/sort/sort_chunk.c \
        srcs/sort/sort_radix.c \
        srcs/sort/sort_greedy.c \
        srcs/sort/sort_cost.c \
        srcs/sort/sort_move.c \
        srcs/sort/sort_print_bench.c \
        srcs/sort/sort_adaptative.c \
        srcs/sort/sort_strategy.c \
        srcs/operations/op_log.c \
        srcs/operations/push.c \
        srcs/operations/reverse_rotate.c \
        srcs/operations/rotate.c \
        srcs/operations/swap.c \
        srcs/utils/parser_utils/parser_check.c \
        srcs/utils/parser_utils/parser_parse_args.c \
        srcs/utils/parser_utils/parser_free.c \
        srcs/utils/stack_utils/stack_append.c \
        srcs/utils/stack_utils/stack_assign_index.c \
        srcs/utils/stack_utils/stack_free.c \
        srcs/utils/stack_utils/stack_is_sorted.c \
        srcs/utils/stack_utils/stack_size.c \
        srcs/utils/stack_utils/stack_disorder.c \
        srcs/utils/stack_utils/stack_init.c \
        srcs/utils/libft_utils/ft_atol.c \
        srcs/utils/libft_utils/ft_isdigit.c \
        srcs/utils/libft_utils/ft_isnumber.c \
        srcs/utils/libft_utils/ft_lstadd_back.c \
        srcs/utils/libft_utils/ft_lstfind.c \
        srcs/utils/libft_utils/ft_lstlast.c \
        srcs/utils/libft_utils/ft_lstnew.c \
        srcs/utils/libft_utils/ft_putnbr_long_fd.c \
        srcs/utils/libft_utils/ft_putdouble_fd.c \
        srcs/utils/libft_utils/ft_putstr_fd.c \
        srcs/utils/libft_utils/ft_split.c \
        srcs/utils/libft_utils/ft_strncmp.c \
        srcs/utils/libft_utils/ft_strlen.c

SRCS = main.c $(COMMON)

BONUS_SRCS = checker_bonus.c \
        srcs/checker/checker_exec_bonus.c \
        srcs/checker/checker_read_bonus.c \
        $(COMMON)

OBJS = $(SRCS:.c=.o)

BONUS_OBJS = $(BONUS_SRCS:.c=.o)

all: $(NAME)

bonus: $(BONUS_NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c $(BONUS_HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re
