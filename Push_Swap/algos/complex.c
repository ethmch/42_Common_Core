/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:25:58 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 12:38:27 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	return_to_a(t_stack **b, t_stack **a, t_bench *bench, int next_k)
{
	int	i;
	int	size;

	i = 0;
	size = stack_size(*b);
	while (*b && i < size)
	{
		if (((*b)->index / next_k) % 2 == 1)
			push_a(b, a, bench);
		else
			rotate_b(b, bench);
		i++;
	}
}

void	radix_sort(t_stack **a, t_stack **b, t_bench *bench, int size)
{
	int	max_index;
	int	k;
	int	i;

	k = 1;
	max_index = size - 1;
	while (max_index / k > 0)
	{
		i = 0;
		size = stack_size(*a);
		while (i < size)
		{
			if (((*a)->index / k) % 2 == 0)
				push_b(a, b, bench);
			else
				rotate_a(a, bench);
			i++;
		}
		k *= 2;
		if (max_index / k > 0)
			return_to_a(b, a, bench, k);
	}
}

void	sort_complex(t_stack **a, t_stack **b, t_bench *bench)
{
	int	size;

	size = stack_size(*a);
	if (is_sorted(*a))
		return ;
	if (size <= 5)
	{
		sort_simple(a, b, bench);
		return ;
	}
	radix_sort(a, b, bench, size);
	while (*b)
		push_a(b, a, bench);
}
