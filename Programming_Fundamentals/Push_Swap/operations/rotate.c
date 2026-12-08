/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cbrouchi <clement.brouchiny@learner.42.te  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:20:02 by cbrouchi          #+#    #+#             */
/*   Updated: 2026/11/30 12:54:02 by cbrouchi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(t_stack **first)
{
	t_stack	*last;
	t_stack	*tmp;

	if (!first || !*first || !(*first)->next)
		return ;
	tmp = *first;
	last = stack_last(*first);
	*first = ((*first)->next);
	last->next = tmp;
	tmp->next = NULL;
}

void	rotate_a(t_stack **first, t_bench *bench)
{
	rotate(first);
	ft_putstr_fd("ra\n", 1);
	bench->count[RA]++;
	bench->total++;
}

void	rotate_b(t_stack **first, t_bench *bench)
{
	rotate(first);
	ft_putstr_fd("rb\n", 1);
	bench->count[RB]++;
	bench->total++;
}

void	rotate_ab(t_stack **first_a, t_stack **first_b, t_bench *bench)
{
	rotate(first_a);
	rotate(first_b);
	ft_putstr_fd("rr\n", 1);
	bench->count[RR]++;
	bench->total++;
}
