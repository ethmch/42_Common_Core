/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:47:47 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 12:48:08 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	read_selector(char **argv, t_bench *bench)
{
	int	nb_selectors;

	nb_selectors = 0;
	argv++;
	while (*argv)
	{
		if (ft_strncmp(*argv, BENCH, ft_strlen(BENCH) + 1) == 0)
			bench->bench_mode = 1;
		else if (is_selector(*argv))
		{
			nb_selectors++;
			if (ft_strncmp(*argv, SIMPLE, ft_strlen(SIMPLE)) == 0)
				bench->strategy = STRAT_SIMPLE;
			else if (ft_strncmp(*argv, MEDIUM, ft_strlen(MEDIUM)) == 0)
				bench->strategy = STRAT_MEDIUM;
			else if (ft_strncmp(*argv, COMPLEX, ft_strlen(COMPLEX)) == 0)
				bench->strategy = STRAT_COMPLEX;
			else if (ft_strncmp(*argv, ADAPTIVE, ft_strlen(ADAPTIVE)) == 0)
				bench->strategy = STRAT_ADAPTIVE;
		}
		argv++;
	}
	if (nb_selectors > 1)
		return (0);
	return (1);
}

static void	init_bench(t_bench *bench)
{
	int	i;

	i = 0;
	while (i < 11)
	{
		bench->count[i] = 0;
		i++;
	}
	bench->total = 0;
	bench->bench_mode = 0;
	bench->disorder = 0;
	bench->strategy = STRAT_ADAPTIVE;
	bench->complexity_class = STRAT_ADAPTIVE;
}

static void	free_all(t_stack **sa, t_stack **sb)
{
	stack_clear(sa);
	stack_clear(sb);
}

int	main(int argc, char **argv)
{
	t_stack	*sa;
	t_stack	*sb;
	t_bench	bench;

	if (argc < 2)
		return (0);
	sa = NULL;
	sb = NULL;
	init_bench(&bench);
	if (!arguments_are_valid(argv) || !read_selector(argv, &bench))
		return (write(2, "Error\n", 6), 1);
	if (!create_stack(&sa, argv))
		return (write(2, "Error\n", 6), 1);
	bench.disorder = how_much_disorder(sa);
	run_strategy(&sa, &sb, &bench);
	if (bench.bench_mode)
		print_bench(&bench);
	free_all(&sa, &sb);
}
