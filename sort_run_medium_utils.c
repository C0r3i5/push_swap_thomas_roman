/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_medium_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:40:36 by rulrich           #+#    #+#             */
/*   Updated: 2026/12/01 09:45:55 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "sort_run_medium_utils.h"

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
void	push_window_to_b(t_mode *mode, int range)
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

/**
 * @brief Returns the 0-based rank of a value in a sorted int array.
 *
 * Uses binary search to find the first position whose entry is not smaller
 * than value. Because the array is sorted and holds unique values, that
 * position is the number of smaller values, which is exactly the rank of
 * value. The search range [lo, hi] shrinks by half on each step.
 *
 * @param vals Sorted array of unique int values.
 * @param size Number of values in the array.
 * @param value The value whose rank should be found. It must be in vals.
 * @return int The 0-based rank of value (0 for the smallest, size - 1 for the largest).
 */
int	rank_of(int *vals, int size, int value)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = size - 1;
	while (lo < hi)
	{
		mid = lo + (hi - lo) / 2;
		if (vals[mid] < value)
			lo = mid + 1;
		else
			hi = mid;
	}
	return (lo);
}
