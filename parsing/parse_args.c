#include "includes/push_swap.h"

t_stack	*parse_args(int argc, char **argv)
{
    int qtd_tokens;
    char **tokens;
    int counter;

    counter = 0;
    while (argv[counter] != NULL)
    {
        qtd_tokens = count_tokens(argv[counter], ' ');
        tokens[counter] = ft_split(argv[counter], ' ');
        counter += qtd_tokens - 1;
        counter++;
    }
}