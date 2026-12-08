/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:42:29 by emechali          #+#    #+#             */
/*   Updated: 2026/11/25 19:59:47 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_stack **first_from, t_stack **first_to)
{
	t_stack	*node;

	if (!first_from || !*first_from)
		return ;
	node = *first_from;
	*first_from = node->next;
	node->next = *first_to;
	*first_to = node;
}

void	push_a(t_stack **stack_b, t_stack **stack_a, t_bench *bench)
{
	if (!*stack_b)
		return ;
	push(stack_b, stack_a);
	ft_putstr_fd("pa\n", 1);
	bench->count[PA]++;
	bench->total++;
}

void	push_b(t_stack **stack_a, t_stack **stack_b, t_bench *bench)
{
	if (!*stack_a)
		return ;
	push(stack_a, stack_b);
	ft_putstr_fd("pb\n", 1);
	bench->count[PB]++;
	bench->total++;
}
