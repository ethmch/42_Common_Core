/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_stack.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 21:51:46 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 19:49:53 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	assign_index(t_stack *stack)
{
	int		count;
	t_stack	*current;
	t_stack	*compare;

	current = stack;
	while (current)
	{
		count = 0;
		compare = stack;
		while (compare)
		{
			if (compare->value < current->value)
				count++;
			compare = compare->next;
		}
		current->index = count;
		current = current->next;
	}
}

int	create_stack(t_stack **s, char **argv)
{
	int		i;
	t_stack	*node;

	i = 1;
	while (argv[i])
	{
		if (!is_selector(argv[i]))
		{
			node = stack_new(ft_atol(argv[i]));
			if (!node)
			{
				stack_clear(s);
				return (0);
			}
			stack_add_back(s, node);
		}
		i++;
	}
	assign_index(*s);
	return (1);
}

int	is_sorted(t_stack *stack)
{
	while (stack && stack->next)
	{
		if (stack->value > stack->next->value)
			return (0);
		else
			stack = stack->next;
	}
	return (1);
}
