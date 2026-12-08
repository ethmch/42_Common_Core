/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbrouchi <clement.brouchiny@learner.42.te  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:52:40 by cbrouchi          #+#    #+#             */
/*   Updated: 2026/12/02 19:48:15 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_pos(t_stack *stack, int target_index)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		if (stack->index == target_index)
			return (pos);
		else
		{
			pos++;
			stack = stack->next;
		}
	}
	return (-1);
}

void	push_min_to_b(t_stack **a, t_stack **b, int target, t_bench *bench)
{
	int	pos;
	int	size;

	pos = get_pos(*a, target);
	size = stack_size(*a);
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			rotate_a(a, bench);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			reverse_rotate_a(a, bench);
			pos++;
		}
	}
	if (is_sorted(*a))
		return ;
	push_b(a, b, bench);
}

void	sort_3(t_stack **a, t_bench *bench)
{
	int	first;
	int	second;
	int	third;

	first = (*a)->index;
	second = (*a)->next->index;
	third = (*a)->next->next->index;
	if (first > second && second < third && first < third)
		swap_a(a, bench);
	else if (first > second && second > third)
	{
		swap_a(a, bench);
		reverse_rotate_a(a, bench);
	}
	else if (first > second && second < third && first > third)
		rotate_a(a, bench);
	else if (first < second && second > third && first < third)
	{
		swap_a(a, bench);
		rotate_a(a, bench);
	}
	else if (first < second && second > third && first > third)
		reverse_rotate_a(a, bench);
}

void	sort_simple(t_stack **a, t_stack **b, t_bench *bench)
{
	int	target;
	int	size;

	target = 0;
	size = stack_size(*a);
	if (is_sorted(*a))
		return ;
	if (size == 2 && !is_sorted(*a))
	{
		swap_a(a, bench);
		return ;
	}
	while (size > 3)
	{
		push_min_to_b(a, b, target, bench);
		target++;
		size--;
	}
	sort_3(a, bench);
	while (*b)
		push_a(b, a, bench);
}
