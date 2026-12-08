/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:20:17 by emechali          #+#    #+#             */
/*   Updated: 2026/12/01 18:29:41 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	adaptive(t_stack **a, t_stack **b, t_bench *bench)
{
	if (bench->disorder < 0.2)
	{
		bench->complexity_class = STRAT_SIMPLE;
		sort_simple(a, b, bench);
	}
	else if (bench->disorder < 0.5)
	{
		bench->complexity_class = STRAT_MEDIUM;
		sort_medium(a, b, bench);
	}
	else
	{
		bench->complexity_class = STRAT_COMPLEX;
		sort_complex(a, b, bench);
	}
}

void	run_strategy(t_stack **a, t_stack **b, t_bench *bench)
{
	bench->complexity_class = bench->strategy;
	if (bench->strategy == STRAT_SIMPLE)
		sort_simple(a, b, bench);
	else if (bench->strategy == STRAT_MEDIUM)
		sort_medium(a, b, bench);
	else if (bench->strategy == STRAT_COMPLEX)
		sort_complex(a, b, bench);
	else
		adaptive(a, b, bench);
}

double	how_much_disorder(t_stack *stack)
{
	int		mistakes;
	int		total_pairs;
	t_stack	*current;
	t_stack	*compare;

	mistakes = 0;
	total_pairs = 0;
	current = stack;
	while (current)
	{
		compare = current->next;
		while (compare)
		{
			total_pairs++;
			if (current->value > compare->value)
				mistakes++;
			compare = compare->next;
		}
		current = current->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}
