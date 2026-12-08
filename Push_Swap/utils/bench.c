/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 12:34:40 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 12:37:03 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_percent(double disorder)
{
	int	hundredths;

	hundredths = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putchar_fd('.', 2);
	ft_putchar_fd(hundredths % 100 / 10 + '0', 2);
	ft_putchar_fd(hundredths % 10 + '0', 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(int strategy, int complexity_class)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strategy == STRAT_SIMPLE)
		ft_putstr_fd("Simple / ", 2);
	else if (strategy == STRAT_MEDIUM)
		ft_putstr_fd("Medium / ", 2);
	else if (strategy == STRAT_COMPLEX)
		ft_putstr_fd("Complex / ", 2);
	else if (strategy == STRAT_ADAPTIVE)
		ft_putstr_fd("Adaptive / ", 2);
	if (complexity_class == STRAT_SIMPLE)
		ft_putstr_fd("O(n^2)\n", 2);
	if (complexity_class == STRAT_MEDIUM)
		ft_putstr_fd("O(n√n)\n", 2);
	if (complexity_class == STRAT_COMPLEX)
		ft_putstr_fd("O(n log n)\n", 2);
}

static void	count_op(char *op, int count, char *end)
{
	ft_putstr_fd(op, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd(end, 2);
}

static void	print_counts(int *counts)
{
	ft_putstr_fd("[bench] ", 2);
	count_op("sa", counts[SA], " ");
	count_op("sb", counts[SB], " ");
	count_op("ss", counts[SS], " ");
	count_op("pa", counts[PA], " ");
	count_op("pb", counts[PB], "\n");
	ft_putstr_fd("[bench] ", 2);
	count_op("ra", counts[RA], " ");
	count_op("rb", counts[RB], " ");
	count_op("rr", counts[RR], " ");
	count_op("rra", counts[RRA], " ");
	count_op("rrb", counts[RRB], " ");
	count_op("rrr", counts[RRR], "\n");
}

void	print_bench(t_bench *bench)
{
	print_percent(bench->disorder);
	print_strategy(bench->strategy, bench->complexity_class);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(bench->total, 2);
	ft_putchar_fd('\n', 2);
	print_counts(bench->count);
}
