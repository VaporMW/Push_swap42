/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visualizer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 13:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 13:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Ferramenta auxiliar independente. Nao faz parte da entrega do push_swap
** e nao e compilada pelo Makefile do projeto.
**
**   cc -Wall -Wextra -Werror visualizer.c -o visualizer
**   ./push_swap 3 2 1 | ./visualizer 3 2 1
*/

#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define VIEW_FULL 0
#define VIEW_COMPACT 1
#define VIEW_PROGRESS 2

#define LINE_MAX_LEN 64
#define INLINE_SHOW 8
#define FULL_LIMIT 20
#define COMPACT_LIMIT 60

typedef struct s_stack
{
	int		*data;
	int		size;
	int		cap;
}	t_stack;

typedef struct s_view
{
	int		mode;
	int		step;
	int		summary;
	int		stride;
	int		width;
	int		tty;
}	t_view;

typedef struct s_run
{
	t_stack	a;
	t_stack	b;
	int		*origin;
	int		count;
	long	ops;
	int		bad_op;
	int		bad_line;
	char	bad_name[LINE_MAX_LEN];
}	t_run;

/* copia uma string com malloc para poder cortar nos espacos sem mexer no argv */
static char	*dup_str(const char *s)
{
	size_t	len;
	char	*copy;

	len = strlen(s);
	copy = malloc(len + 1);
	if (copy != NULL)
		memcpy(copy, s, len + 1);
	return (copy);
}

static int	stack_init(t_stack *s, int cap)
{
	s->data = malloc(sizeof(int) * (size_t)(cap + 1));
	s->size = 0;
	s->cap = cap;
	return (s->data != NULL);
}

static void	stack_release(t_stack *s)
{
	free(s->data);
	s->data = NULL;
	s->size = 0;
}

static void	st_swap(t_stack *s)
{
	int	tmp;

	if (s->size < 2)
		return ;
	tmp = s->data[0];
	s->data[0] = s->data[1];
	s->data[1] = tmp;
}

/* tira o topo de src e enfia no topo de dst, empurrando o resto para baixo */
static void	st_push(t_stack *dst, t_stack *src)
{
	if (src->size == 0)
		return ;
	memmove(&dst->data[1], &dst->data[0], (size_t)dst->size * sizeof(int));
	dst->data[0] = src->data[0];
	dst->size++;
	memmove(&src->data[0], &src->data[1],
		(size_t)(src->size - 1) * sizeof(int));
	src->size--;
}

static void	st_rotate(t_stack *s)
{
	int	first;

	if (s->size < 2)
		return ;
	first = s->data[0];
	memmove(&s->data[0], &s->data[1], (size_t)(s->size - 1) * sizeof(int));
	s->data[s->size - 1] = first;
}

static void	st_rrotate(t_stack *s)
{
	int	last;

	if (s->size < 2)
		return ;
	last = s->data[s->size - 1];
	memmove(&s->data[1], &s->data[0], (size_t)(s->size - 1) * sizeof(int));
	s->data[0] = last;
}

static int	apply_op(const char *op, t_stack *a, t_stack *b)
{
	if (strcmp(op, "sa") == 0)
		st_swap(a);
	else if (strcmp(op, "sb") == 0)
		st_swap(b);
	else if (strcmp(op, "ss") == 0)
	{
		st_swap(a);
		st_swap(b);
	}
	else if (strcmp(op, "pa") == 0)
		st_push(a, b);
	else if (strcmp(op, "pb") == 0)
		st_push(b, a);
	else if (strcmp(op, "ra") == 0)
		st_rotate(a);
	else if (strcmp(op, "rb") == 0)
		st_rotate(b);
	else if (strcmp(op, "rr") == 0)
	{
		st_rotate(a);
		st_rotate(b);
	}
	else if (strcmp(op, "rra") == 0)
		st_rrotate(a);
	else if (strcmp(op, "rrb") == 0)
		st_rrotate(b);
	else if (strcmp(op, "rrr") == 0)
	{
		st_rrotate(a);
		st_rrotate(b);
	}
	else
		return (0);
	return (1);
}

/* mesmo criterio do push_swap: sinal opcional, so digitos, sem estourar o int */
static int	parse_number(const char *s, int *out)
{
	long	value;
	int		sign;
	int		digits;

	value = 0;
	sign = 1;
	digits = 0;
	if (*s == '+' || *s == '-')
	{
		if (*s == '-')
			sign = -1;
		s++;
	}
	while (*s >= '0' && *s <= '9')
	{
		value = value * 10 + (*s - '0');
		if (value * sign > INT_MAX || value * sign < INT_MIN)
			return (0);
		digits++;
		s++;
	}
	if (digits == 0 || *s != '\0')
		return (0);
	*out = (int)(value * sign);
	return (1);
}

static int	is_flag(const char *s)
{
	return (strcmp(s, "--step") == 0 || strcmp(s, "--summary") == 0);
}

static int	add_token(const char *tok, int *values, int *count)
{
	int	value;
	int	i;

	if (!parse_number(tok, &value))
	{
		fprintf(stderr, "Erro: argumento invalido: \"%s\"\n", tok);
		return (0);
	}
	i = 0;
	while (i < *count)
	{
		if (values[i] == value)
		{
			fprintf(stderr, "Erro: numero duplicado: %d\n", value);
			return (0);
		}
		i++;
	}
	values[*count] = value;
	(*count)++;
	return (1);
}

static int	count_tokens(const char *s, int *empty)
{
	int	i;
	int	total;

	i = 0;
	total = 0;
	while (s[i] != '\0')
	{
		while (s[i] == ' ')
			i++;
		if (s[i] == '\0')
			break ;
		total++;
		while (s[i] != '\0' && s[i] != ' ')
			i++;
	}
	if (total == 0)
		*empty = 1;
	return (total);
}

static int	parse_one_arg(const char *arg, int *values, int *count)
{
	char	*copy;
	int		i;
	int		start;

	copy = dup_str(arg);
	if (copy == NULL)
		return (0);
	i = 0;
	while (copy[i] != '\0')
	{
		while (copy[i] == ' ')
			i++;
		if (copy[i] == '\0')
			break ;
		start = i;
		while (copy[i] != '\0' && copy[i] != ' ')
			i++;
		if (copy[i] == ' ')
			copy[i++] = '\0';
		if (!add_token(&copy[start], values, count))
		{
			free(copy);
			return (0);
		}
	}
	free(copy);
	return (1);
}

static int	scan_flags(int argc, char **argv, t_view *v)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (strcmp(argv[i], "--step") == 0)
			v->step = 1;
		else if (strcmp(argv[i], "--summary") == 0)
			v->summary = 1;
		else if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			fprintf(stderr, "Erro: opcao desconhecida: \"%s\"\n", argv[i]);
			return (0);
		}
		i++;
	}
	return (1);
}

static int	collect_values(int argc, char **argv, int **values, int *count)
{
	int	i;
	int	total;
	int	empty;

	total = 0;
	empty = 0;
	i = 1;
	while (i < argc)
	{
		if (!is_flag(argv[i]))
			total += count_tokens(argv[i], &empty);
		i++;
	}
	if (empty || total == 0)
	{
		fprintf(stderr, "Erro: nenhum numero valido recebido\n");
		return (0);
	}
	*values = malloc(sizeof(int) * (size_t)total);
	if (*values == NULL)
		return (0);
	*count = 0;
	i = 1;
	while (i < argc)
	{
		if (!is_flag(argv[i]) && !parse_one_arg(argv[i], *values, count))
			return (0);
		i++;
	}
	return (1);
}

static int	num_width(const int *values, int n)
{
	char	buf[16];
	int		i;
	int		best;
	int		len;

	best = 7;
	i = 0;
	while (i < n)
	{
		len = snprintf(buf, sizeof(buf), "%d", values[i]);
		if (len > best)
			best = len;
		i++;
	}
	return (best + 2);
}

/* escolhe sozinho o nivel de detalhe: quanto maior a pilha, menos linhas */
static void	setup_view(t_view *v, int n)
{
	if (n <= FULL_LIMIT)
		v->mode = VIEW_FULL;
	else if (n <= COMPACT_LIMIT)
		v->mode = VIEW_COMPACT;
	else
		v->mode = VIEW_PROGRESS;
	if (v->step && v->mode == VIEW_PROGRESS)
		v->mode = VIEW_COMPACT;
	v->stride = n / 2;
	if (v->stride < 25)
		v->stride = 25;
	v->tty = -1;
	if (v->step && !v->summary)
	{
		if (isatty(STDOUT_FILENO) || isatty(STDERR_FILENO))
			v->tty = open("/dev/tty", O_RDONLY);
		if (v->tty < 0)
			fprintf(stderr,
				"Aviso: sem terminal interativo, --step nao vai pausar\n");
	}
}

static void	wait_enter(t_view *v)
{
	char	c;

	if (v->tty < 0)
		return ;
	printf("  [Enter para continuar]");
	fflush(stdout);
	while (read(v->tty, &c, 1) == 1 && c != '\n')
		;
	printf("\n");
}

static int	is_sorted(const t_stack *s)
{
	int	i;

	i = 1;
	while (i < s->size)
	{
		if (s->data[i - 1] > s->data[i])
			return (0);
		i++;
	}
	return (1);
}

static void	sort_ints(int *arr, int n)
{
	int	i;
	int	j;
	int	key;

	i = 1;
	while (i < n)
	{
		key = arr[i];
		j = i - 1;
		while (j >= 0 && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
		i++;
	}
}

/* junta A e B, ordena e compara com a entrada original ordenada */
static int	elements_preserved(t_run *r)
{
	int	*seen;
	int	*want;
	int	i;
	int	same;

	if (r->a.size + r->b.size != r->count)
		return (0);
	seen = malloc(sizeof(int) * (size_t)r->count);
	want = malloc(sizeof(int) * (size_t)r->count);
	if (seen == NULL || want == NULL)
	{
		free(seen);
		free(want);
		return (0);
	}
	memcpy(seen, r->a.data, (size_t)r->a.size * sizeof(int));
	memcpy(&seen[r->a.size], r->b.data, (size_t)r->b.size * sizeof(int));
	memcpy(want, r->origin, (size_t)r->count * sizeof(int));
	sort_ints(seen, r->count);
	sort_ints(want, r->count);
	i = 0;
	same = 1;
	while (i < r->count)
	{
		if (seen[i] != want[i])
			same = 0;
		i++;
	}
	free(seen);
	free(want);
	return (same);
}

static void	print_full(t_stack *a, t_stack *b, t_view *v)
{
	int	rows;
	int	i;

	printf("%-*s%s\n", v->width, "STACK A", "STACK B");
	rows = a->size;
	if (b->size > rows)
		rows = b->size;
	if (rows == 0)
	{
		printf("(as duas pilhas estao vazias)\n");
		return ;
	}
	i = 0;
	while (i < rows)
	{
		if (i < a->size && i < b->size)
			printf("%-*d%d\n", v->width, a->data[i], b->data[i]);
		else if (i < a->size)
			printf("%d\n", a->data[i]);
		else
			printf("%-*s%d\n", v->width, "", b->data[i]);
		i++;
	}
}

static void	print_inline(const char *name, t_stack *s)
{
	int	i;

	printf("%s(%d):", name, s->size);
	if (s->size == 0)
		printf(" -");
	i = 0;
	while (i < s->size && i < INLINE_SHOW)
	{
		printf(" %d", s->data[i]);
		i++;
	}
	if (s->size > INLINE_SHOW)
		printf(" ...");
}

static void	print_flags_line(t_run *r)
{
	printf("A ordenada: %s\n", is_sorted(&r->a) ? "sim" : "nao");
	printf("B vazia: %s\n", r->b.size == 0 ? "sim" : "nao");
}

static void	show_step(t_run *r, t_view *v, const char *op)
{
	if (v->mode == VIEW_FULL)
	{
		printf("Operacao %ld: %s\n\n", r->ops, op);
		print_full(&r->a, &r->b, v);
		printf("\n");
		print_flags_line(r);
		printf("\n");
	}
	else
	{
		printf("Operacao %-6ld %-4s| ", r->ops, op);
		print_inline("A", &r->a);
		printf(" | ");
		print_inline("B", &r->b);
		printf("\n");
	}
}

static void	show_state(t_run *r, t_view *v, const char *title)
{
	printf("=== %s ===\n\n", title);
	if (v->mode == VIEW_FULL)
	{
		print_full(&r->a, &r->b, v);
		printf("\n");
	}
	else
	{
		print_inline("A", &r->a);
		printf("\n");
		print_inline("B", &r->b);
		printf("\n\n");
	}
	print_flags_line(r);
	printf("\n");
}

static void	show_mode_note(t_view *v, int n)
{
	if (v->summary)
	{
		printf("Modo: resumo (--summary)\n\n");
		return ;
	}
	if (v->mode == VIEW_FULL)
		printf("Modo: detalhado%s\n\n", v->step ? " passo a passo" : "");
	else if (v->mode == VIEW_COMPACT)
		printf("Modo: compacto (%d numeros, uma linha por operacao)%s\n\n",
			n, v->step ? " passo a passo" : "");
	else
		printf("Modo: progresso (%d numeros, uma linha a cada %d operacoes)\n\n",
			n, v->stride);
}

static int	report(t_run *r, t_view *v)
{
	int	sorted;
	int	empty;
	int	kept;
	int	ok;

	sorted = is_sorted(&r->a);
	empty = (r->b.size == 0);
	kept = elements_preserved(r);
	ok = (sorted && empty && kept && !r->bad_op);
	if (r->bad_op)
		fprintf(stderr, "Erro: operacao desconhecida na linha %d: \"%s\"\n",
			r->bad_line, r->bad_name);
	printf("RESULTADO: %s\n", ok ? "OK" : "KO");
	printf("Stack A ordenada: %s\n", sorted ? "SIM" : "NAO");
	printf("Stack B vazia: %s\n", empty ? "SIM" : "NAO");
	printf("Elementos preservados: %s\n", kept ? "SIM" : "NAO");
	printf("Total de operacoes: %ld\n", r->ops);
	(void)v;
	return (ok);
}

static int	read_line(char *buf, int cap)
{
	int	len;
	int	c;

	len = 0;
	c = fgetc(stdin);
	if (c == EOF)
		return (-1);
	while (c != EOF && c != '\n')
	{
		if (len < cap - 1)
			buf[len++] = (char)c;
		else
			len = cap;
		c = fgetc(stdin);
	}
	if (len >= cap)
	{
		buf[cap - 1] = '\0';
		return (cap);
	}
	buf[len] = '\0';
	if (len > 0 && buf[len - 1] == '\r')
		buf[--len] = '\0';
	return (len);
}

static void	remember_bad(t_run *r, const char *line)
{
	r->bad_op = 1;
	r->bad_line = (int)r->ops + 1;
	snprintf(r->bad_name, sizeof(r->bad_name), "%s", line);
}

static void	replay(t_run *r, t_view *v)
{
	char	line[LINE_MAX_LEN];
	int		len;

	len = read_line(line, LINE_MAX_LEN);
	while (len >= 0)
	{
		if (len >= LINE_MAX_LEN || !apply_op(line, &r->a, &r->b))
		{
			remember_bad(r, line);
			return ;
		}
		r->ops++;
		if (!v->summary)
		{
			if (v->mode != VIEW_PROGRESS)
			{
				show_step(r, v, line);
				if (v->step)
					wait_enter(v);
			}
			else if (r->ops % v->stride == 0)
				show_step(r, v, line);
		}
		len = read_line(line, LINE_MAX_LEN);
	}
}

static int	build_run(t_run *r, int *values, int count)
{
	int	i;

	r->origin = values;
	r->count = count;
	r->ops = 0;
	r->bad_op = 0;
	r->bad_line = 0;
	r->bad_name[0] = '\0';
	if (!stack_init(&r->a, count) || !stack_init(&r->b, count))
		return (0);
	i = 0;
	while (i < count)
	{
		r->a.data[i] = values[i];
		i++;
	}
	r->a.size = count;
	return (1);
}

static void	usage(const char *prog)
{
	fprintf(stderr, "uso: %s [--step|--summary] <numeros>\n", prog);
	fprintf(stderr, "exemplo: ./push_swap 3 2 1 | %s 3 2 1\n", prog);
}

int	main(int argc, char **argv)
{
	t_view	view;
	t_run	run;
	int		*values;
	int		count;
	int		ok;

	values = NULL;
	count = 0;
	memset(&view, 0, sizeof(view));
	view.tty = -1;
	if (argc < 2)
		return (usage(argv[0]), 1);
	if (!scan_flags(argc, argv, &view)
		|| !collect_values(argc, argv, &values, &count))
		return (free(values), 1);
	view.width = num_width(values, count);
	setup_view(&view, count);
	if (!build_run(&run, values, count))
		return (free(values), 1);
	show_mode_note(&view, count);
	show_state(&run, &view, "ESTADO INICIAL");
	replay(&run, &view);
	show_state(&run, &view, "ESTADO FINAL");
	ok = report(&run, &view);
	stack_release(&run.a);
	stack_release(&run.b);
	free(values);
	if (view.tty >= 0)
		close(view.tty);
	return (!ok);
}
