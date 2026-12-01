/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_complex.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twalter <twalter@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:52:41 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 10:40:13 by twalter          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/// @brief Count the length (digits) of a int value in binary format.
/// Example: 5 -> 101 -> 3 digits
/// @param value Integer 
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

/// @brief Extract von digit (binary 0/1) from a number starts from 0
/// Example: Number 5, Digit 1 -> 101 -> 0
/// @param value Integer number
/// @param digit Position of the digit start from 0
static size_t	get_digits_bin(int value, size_t digit)
{
	unsigned int	un_value;

	un_value = (unsigned int)value;
	return ((un_value >> digit) & 1);
}

/// @brief Sort all number in two baskets and back into one
/// @param mode Program configuration and operation counters
/// @param digit Position of the digit that should be compared start from 0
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

/// @brief O(n^2) Assigns normalized zero-based ranks to all nodes in stack a
/// Compare each nodes vlaue against every other node node in stack a and
/// store the count of smaller numbers in mode.helper.
/// The smalles number receives rank 0, the largest on size_a-1
/// @param mode Program configuration and operation counters
static void	calculate_rank(t_mode *mode)
{
	t_node	*cur;
	t_node	*cmp;
	size_t	idx_out;
	size_t	idx_in;

	idx_out = 0;
	cur = mode->head_a;
	while (idx_out < mode->size_a)
	{
		idx_in = 0;
		cur->helper = 0;
		cmp = mode->head_a;
		while (idx_in < mode->size_a)
		{
			if (cur->value > cmp->value)
				cur->helper++;
			cmp = cmp->bottom;
			idx_in++;
		}
		cur = cur->bottom;
		idx_out++;
	}
}

/// @brief Sorts stack a in ascending order using a base-2 radix sort algo.
/// Assigns normalized zero-based ranks to all elements and interates through
/// each bit position from the least significant bit to the most one.
/// Elements with 0 at the current bit position are pushed to stack b, while
/// Elements with 1 are rotated in stack a, before everzthing pushed back in 
/// stack a.
/// O(n log n) for the radix sort
/// @param mode Program configuration and operation counters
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
