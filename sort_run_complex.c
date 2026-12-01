/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_complex.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twalter <twalter@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:52:41 by twalter           #+#    #+#             */
/*   Updated: 2026/11/26 13:00:26 by twalter          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static size_t	count_digits_bin(int value)
{
	size_t	count;
	long	un_value;

	count = 0;
	un_value = (unsigned int)value;
	while (un_value > 0)
	{
		un_value >>= 1;
		count++;
	}
	return (count);
}

static size_t	get_digits_bin(int value, size_t digit)
{
	unsigned int	un_value;

	un_value = (unsigned int)value;
	return ((un_value >> digit) & 1);
}

static void	sort_inner(t_mode *mode, size_t idx_digit)
{
	t_node	*cur;
	size_t	idx_list;

	cur = mode->head_a;
	idx_list = 0;
	while (idx_list < mode->size_a)
	{
		if (get_digits_bin(cur->helper, idx_digit) == 0)
			pb(mode);
		else
		{
			ra(mode);
			idx_list++;
		}
		cur = mode->head_a;
	}
	while (mode->size_b > 0)
		pa(mode);
}

void	sort_complex(t_mode *mode)
{
	size_t	idx_digit;
	size_t	digits;

	calculate_rank(mode);
	idx_digit = 0;
	digits = count_digits_bin(mode->size_a - 1);
	while (idx_digit < digits)
	{
		sort_inner(mode, idx_digit);
		if (compute_disorder(*mode) == 0.0)
			break ;
		idx_digit++;
	}
}
