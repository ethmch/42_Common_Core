/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 19:08:10 by emechali          #+#    #+#             */
/*   Updated: 2026/12/02 20:26:08 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# define SIMPLE "--simple"
# define MEDIUM "--medium"
# define COMPLEX "--complex"
# define ADAPTIVE "--adaptive"
# define BENCH "--bench"

# define STRAT_SIMPLE 0
# define STRAT_MEDIUM 1
# define STRAT_COMPLEX 2
# define STRAT_ADAPTIVE 3

# define SA 0
# define SB 1
# define SS 2
# define PA 3
# define PB 4
# define RA 5
# define RB 6
# define RR 7
# define RRA 8
# define RRB 9
# define RRR 10

# include "libft/libft.h"
# include <stdlib.h>
# include <unistd.h>

typedef struct s_stack
{
	int				value;
	struct s_stack	*next;
	int				index;
}					t_stack;

typedef struct s_bench
{
	int		count[11];
	int		total;
	int		bench_mode;
	double	disorder;
	int		strategy;
	int		complexity_class;
}					t_bench;

// sort operators

void				swap_a(t_stack **first, t_bench *bench);
void				swap_b(t_stack **first, t_bench *bench);
void				swap_ab(t_stack **first_a, t_stack **first_b,
						t_bench *bench);
void				push_a(t_stack **first_from, t_stack **first_to,
						t_bench *bench);
void				push_b(t_stack **first_from, t_stack **first_to,
						t_bench *bench);
void				reverse_rotate_a(t_stack **first, t_bench *bench);
void				reverse_rotate_b(t_stack **first, t_bench *bench);
void				reverse_rotate_ab(t_stack **first_a, t_stack **first_b,
						t_bench *bench);
void				rotate_a(t_stack **first, t_bench *bench);
void				rotate_b(t_stack **first, t_bench *bench);
void				rotate_ab(t_stack **first_a, t_stack **first_b,
						t_bench *bench);

// stack management functions

int					arguments_are_valid(char **argv);
int					create_stack(t_stack **s, char **argv);
int					is_selector(char *arg);
long				ft_atol(const char *nptr);
int					is_sorted(t_stack *stack);

t_stack				*stack_new(int value);
t_stack				*stack_last(t_stack *lst);
void				stack_add_back(t_stack **lst, t_stack *new);
void				stack_clear(t_stack **stack);
int					stack_size(t_stack *stack);

void				adaptive(t_stack **a, t_stack **b, t_bench *bench);
void				run_strategy(t_stack **a, t_stack **b, t_bench *bench);
double				how_much_disorder(t_stack *stack);

void				print_bench(t_bench *bench);

// algo sort functions

void				sort_simple(t_stack **a, t_stack **b, t_bench *bench);
int					get_pos(t_stack *stack, int target_index);
void				push_min_to_b(t_stack **a, t_stack **b, int target,
						t_bench *bench);
void				sort_3(t_stack **a, t_bench *bench);

void				sort_medium(t_stack **a, t_stack **b, t_bench *bench);
int					closest_in_range(t_stack *a, int *range);
void				move_to_top(t_stack **stack, int pos, int is_b,
						t_bench *bench);
void				push_chunks(t_stack **a, t_stack **b, t_bench *bench,
						int chunk_size);
void				push_back(t_stack **a, t_stack **b, t_bench *bench);

void				sort_complex(t_stack **a, t_stack **b, t_bench *bench);
void				radix_sort(t_stack **a, t_stack **b, t_bench *bench,
						int size);
void				return_to_a(t_stack **b, t_stack **a, t_bench *bench,
						int next_k);

#endif
