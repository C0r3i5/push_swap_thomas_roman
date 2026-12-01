/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twalter <twalter@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:51:46 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 09:40:47 by twalter          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/**
 * @brief Finds the current index position of the minimum value in stack A.
 *
 * Traverses stack A from top to bottom without modifying it and returns the
 * 0-based offset of the node containing the smallest integer value.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 * @return size_t The 0-based position of the smallest element in stack A.
 */
static size_t	find_min_pos_a(t_mode *mode)
{
	t_node	*cur;
	size_t	pos;
	size_t	min_pos;
	int		min_val;

	cur = mode->head_a;
	min_val = cur->value;
	min_pos = 0;
	pos = 0;
	while (pos < mode->size_a)
	{
		if (cur->value < min_val)
		{
			min_val = cur->value;
			min_pos = pos;
		}
		cur = cur->bottom;
		pos++;
	}
	return (min_pos);
}

/**
 * @brief Rotates the smallest element of stack A to the top and pushes it to B.
 *
 * Determines the shortest rotation path (ra for the upper half, rra for the
 * lower half) based on find_min_pos_a and moves the minimum node onto stack B.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
static void	push_min_to_b(t_mode *mode)
{
	size_t	pos;

	pos = find_min_pos_a(mode);
	if (pos <= mode->size_a / 2)
	{
		while (pos-- > 0)
			ra(mode);
	}
	else
	{
		while (pos++ < mode->size_a)
			rra(mode);
	}
	pb(mode);
}

/**
 * @brief Sorts stack A in ascending order using simple min-extraction (O(n^2)).
 *
 * Handles edge cases for 0 to 2 elements directly, repeatedly extracts the
 * smallest elements to stack B until three remain, sorts the final three
 * in place, and pushes all elements back to stack A.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
void	sort_simple(t_mode *mode)
{
	while (mode->size_a > 1)
		push_min_to_b(mode);
	while (mode->size_b > 0)
		pa(mode);
}
