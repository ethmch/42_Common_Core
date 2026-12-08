/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:52:24 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 20:33:08 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	closest_in_range(t_stack *a, int *range)
{
	int	first;
	int	last;
	int	pos;

	pos = 0;
	first = -1;
	last = -1;
	while (a)
	{
		if (a->index >= range[0] && a->index <= range[1])
		{
			if (first == -1)
				first = pos;
			last = pos;
		}
		a = a->next;
		pos++;
	}
	if (first <= pos - last)
		return (first);
	return (last);
}

void	move_to_top(t_stack **stack, int pos, int is_b, t_bench *bench)
{
	int	size;

	size = stack_size(*stack);
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			if (is_b)
				rotate_b(stack, bench);
			else
				rotate_a(stack, bench);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			if (is_b)
				reverse_rotate_b(stack, bench);
			else
				reverse_rotate_a(stack, bench);
			pos++;
		}
	}
}

void	push_chunks(t_stack **a, t_stack **b, t_bench *bench, int chunk_size)
{
	int	range[2];
	int	max_index;
	int	i;

	max_index = stack_size(*a) - 1;
	range[0] = 0;
	range[1] = chunk_size - 1;
	while (*a)
	{
		if (range[1] > max_index)
			range[1] = max_index;
		i = range[0];
		while (i <= range[1])
		{
			move_to_top(a, closest_in_range(*a, range), 0, bench);
			push_b(a, b, bench);
			if ((*b)->next && (*b)->index < range[0] + chunk_size / 2)
				rotate_b(b, bench);
			i++;
		}
		range[0] += chunk_size;
		range[1] += chunk_size;
	}
}

void	push_back(t_stack **a, t_stack **b, t_bench *bench)
{
	while (*b)
	{
		move_to_top(b, get_pos(*b, stack_size(*b) - 1), 1, bench);
		push_a(b, a, bench);
	}
}

void	sort_medium(t_stack **a, t_stack **b, t_bench *bench)
{
	int	chunk_nb;
	int	size;

	size = stack_size(*a);
	if (is_sorted(*a))
		return ;
	if (size <= 5)
	{
		sort_simple(a, b, bench);
		return ;
	}
	chunk_nb = 1;
	while ((chunk_nb + 1) * (chunk_nb + 1) <= size)
		chunk_nb++;
	push_chunks(a, b, bench, (size / chunk_nb) * 2);
	push_back(a, b, bench);
}
