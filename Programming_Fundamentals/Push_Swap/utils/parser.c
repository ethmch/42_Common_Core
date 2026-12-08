/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emechali <emechali@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 20:48:09 by emechali          #+#    #+#             */
/*   Updated: 2026/12/01 16:55:37 by emechali         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_selector(char *arg)
{
	if (ft_strncmp(arg, SIMPLE, ft_strlen(SIMPLE) + 1) == 0)
		return (1);
	else if (ft_strncmp(arg, MEDIUM, ft_strlen(MEDIUM) + 1) == 0)
		return (1);
	else if (ft_strncmp(arg, COMPLEX, ft_strlen(COMPLEX) + 1) == 0)
		return (1);
	else if (ft_strncmp(arg, ADAPTIVE, ft_strlen(ADAPTIVE) + 1) == 0)
		return (1);
	else if (ft_strncmp(arg, BENCH, ft_strlen(BENCH) + 1) == 0)
		return (1);
	return (0);
}

long	ft_atol(const char *nptr)
{
	int		i;
	long	result;
	int		sign;

	i = 0;
	sign = 1;
	result = 0;
	while ((nptr[i] >= 7 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		if (result > 2147483648)
			return (result * sign);
		i++;
	}
	return (result * sign);
}

static int	string_is_valid(char *arg)
{
	int	i;

	if (is_selector(arg))
		return (1);
	i = 0;
	while ((arg[i] >= 7 && arg[i] <= 13) || arg[i] == 32)
		i++;
	if (arg[i] == '-' || arg[i] == '+')
		i++;
	if (arg[i] == '\0')
		return (0);
	while (ft_isdigit(arg[i]))
		i++;
	if (!ft_isdigit(arg[i]) && arg[i] != 0)
		return (0);
	if (ft_atol(arg) > 2147483647 || ft_atol(arg) < -2147483648)
		return (0);
	return (1);
}

static int	argument_is_dup(char **argv)
{
	int		i;
	int		j;
	long	number;

	i = 1;
	while (argv[i])
	{
		number = ft_atol(argv[i]);
		j = i + 1;
		while (argv[j] && !is_selector(argv[i]))
		{
			if (ft_atol(argv[j]) == number && !is_selector(argv[j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	arguments_are_valid(char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		if (!string_is_valid(argv[i]))
			return (0);
		i++;
	}
	if (argument_is_dup(argv))
		return (0);
	return (1);
}
