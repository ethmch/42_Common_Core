/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:56:54 by emechali          #+#    #+#             */
/*   Updated: 2026/11/25 20:20:14 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	reverse_rotate(t_stack **first)
{
	t_stack	*last;
	t_stack	*i;

	if (!first || !*first || !(*first)->next)
		return ;
	last = stack_last(*first);
	last->next = *first;
	*first = last;
	i = *first;
	while (i->next != last)
		i = i->next;
	i->next = NULL;
}

void	reverse_rotate_a(t_stack **first, t_bench *bench)
{
	reverse_rotate(first);
	ft_putstr_fd("rra\n", 1);
	bench->count[RRA]++;
	bench->total++;
}

void	reverse_rotate_b(t_stack **first, t_bench *bench)
{
	reverse_rotate(first);
	ft_putstr_fd("rrb\n", 1);
	bench->count[RRB]++;
	bench->total++;
}

void	reverse_rotate_ab(t_stack **first_a, t_stack **first_b, t_bench *bench)
{
	reverse_rotate(first_a);
	reverse_rotate(first_b);
	ft_putstr_fd("rrr\n", 1);
	bench->count[RRR]++;
	bench->total++;
}
