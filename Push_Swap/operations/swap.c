/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:16:40 by emechali          #+#    #+#             */
/*   Updated: 2026/11/25 20:15:09 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_stack **first)
{
	t_stack	*tmp;

	if (!(*first) || !(*first)->next)
		return ;
	tmp = (*first)->next;
	(*first)->next = tmp->next;
	tmp->next = *first;
	*first = tmp;
}

void	swap_a(t_stack **first, t_bench *bench)
{
	swap(first);
	ft_putstr_fd("sa\n", 1);
	bench->count[SA]++;
	bench->total++;
}

void	swap_b(t_stack **first, t_bench *bench)
{
	swap(first);
	ft_putstr_fd("sb\n", 1);
	bench->count[SB]++;
	bench->total++;
}

void	swap_ab(t_stack **first_a, t_stack **first_b, t_bench *bench)
{
	swap(first_a);
	swap(first_b);
	ft_putstr_fd("ss\n", 1);
	bench->count[SS]++;
	bench->total++;
}
