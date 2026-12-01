/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_operations_utils.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:36:27 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 09:34:15 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/// @brief Rotate stack a to bring the node at pos to the top via shortest path
/// @param mode Program configuration and operation counters
/// @param pos Zero-based target index in stack a
void	rotate_to_pos(t_mode *mode, size_t pos)
{
	size_t	steps;

	if (pos <= mode->size_a / 2)
	{
		while (pos-- > 0)
			ra(mode);
		return ;
	}
	steps = mode->size_a - pos;
	while (steps-- > 0)
		rra(mode);
}

/// @brief Find the insertion index in stack a for val
/// @param mode Program configuration and operation counters
/// @param val Value to insert from stack b
/// @return Zero-based target index in stack a
size_t	find_insert_pos(t_mode *mode, int val)
{
	t_node	*cur;
	size_t	idx;
	size_t	pos;

	pos = 0;
	cur = mode->head_a;
	idx = 0;
	while (idx < mode->size_a && mode->size_a >= 2)
	{
		if (cur->value < val && val < cur->bottom->value)
			return ((idx + 1) % mode->size_a);
		if (cur->value > cur->bottom->value
			&& (val > cur->value || val < cur->bottom->value))
			return ((idx + 1) % mode->size_a);
		cur = cur->bottom;
		idx++;
	}
	return (pos);
}

/**
 * find_max_pos_b - Finds the index of the maximum value in stack B.
 * @mode: Program state containing stack B and its size.
 *
 * Return: Zero-based index of the maximum-value node in stack B.
 *         Requires stack B to be non-empty.
 */
size_t	find_max_pos_b(t_mode *mode)
{
	t_node	*cur;
	size_t	idx;
	size_t	max_pos;
	int		max_value;

	if (!mode || !mode->head_b || mode->size_b == 0)
		return (0);
	cur = mode->head_b;
	max_value = cur->value;
	max_pos = 0;
	idx = 0;
	while (cur && idx < mode->size_b)
	{
		if (cur->value > max_value)
		{
			max_value = cur->value;
			max_pos = idx;
		}
		cur = cur->bottom;
		idx++;
	}
	return (max_pos);
}

/**
 * @brief Rotates stack B to bring the element at the given index to the top.
 *
 * Calculates the shortest rotation path based on the stack size. If the target
 * position is in the upper half (or middle), it rotates upwards using `rb`.
 * Otherwise, it rotates downwards using `rrb`. Does nothing if stack B is empty
 * or if the target position is out of bounds.
 *
 * @param mode Pointer to the main structure containing stack B and its size.
 * @param pos  The 0-based index of the target element in stack B.
 */
void	rotate_b_to_pos(t_mode *mode, size_t pos)
{
	size_t	steps;

	if (mode->size_b == 0 || pos >= mode->size_b)
		return ;
	if (pos <= mode->size_b / 2)
	{
		while (pos > 0)
		{
			rb(mode);
			pos--;
		}
		return ;
	}
	steps = mode->size_b - pos;
	while (steps > 0)
	{
		rrb(mode);
		steps--;
	}
}

/**
 * @brief Pushes all elements from stack A to stack B using a sliding window.
 *
 * Builds an hourglass distribution on stack B in a single pass: elements
 * with rank <= i are pushed and rotated to the bottom (pb + rb), elements
 * within i + range stay at the top (pb), and larger elements are rotated (ra).
 *
 * @param mode Pointer to the main program structure holding both stacks.
 * @param range The sliding window width controlling push thresholds.
 */
static void	push_window_to_b(t_mode *mode, int range)
{
	int	i;

	i = 0;
	while (mode->head_a != NULL)
	{
		if (mode->head_a->helper <= i)
		{
			pb(mode);
			rb(mode);
			i++;
		}
		else if (mode->head_a->helper <= i + range)
		{
			pb(mode);
			i++;
		}
		else
			ra(mode);
	}
}
