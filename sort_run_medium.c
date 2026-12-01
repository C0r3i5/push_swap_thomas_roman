/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_medium.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:52:23 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 09:38:18 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/**
 * @brief Determines the fine-tuned sliding window range based on element count.
 *
 * Returns empirically tuned window sizes for small (5), medium (15 for <= 100),
 * and large (34 for <= 500) stacks, scaling dynamically above 500 elements to
 * keep total operations well below the 42 evaluation thresholds.
 *
 * @param size The total number of elements to sort.
 * @return int The optimal window range used when pushing elements to stack B.
 */
static int	get_range(size_t size)
{
	if (size <= 20)
		return (5);
	if (size <= 100)
		return (15);
	if (size <= 500)
		return (34);
	return ((size * 6) / 100 + 4);
}

/**
 * @brief Compares two int values for use with qsort.
 *
 * qsort passes pointers to two array elements. The function reads the
 * integers behind them and returns a negative value if the first comes
 * before the second, zero if they are equal, and a positive value if the
 * first comes after the second. This sorts the array in ascending order.
 *
 * @param a Pointer to the first int value.
 * @param b Pointer to the second int value.
 * @return int 1 if a > b, -1 if a < b, 0 if a == b.
 */
static int	cmp_int(const void *a, const void *b)
{
	int	x;
	int	y;

	x = *(const int *)a;
	y = *(const int *)b;
	return ((x > y) - (x < y));
}

/**
 * @brief Copies the values of stack A into a plain int array.
 *
 * Walks through stack A from the top node, following the bottom pointers,
 * and stores each node's value in vals in that order. The copy stops after
 * size values or earlier if the list ends. Stack A itself is not changed.
 *
 * @param stack Pointer to the top node of stack A.
 * @param vals Array that must have room for at least size int values.
 * @param size Number of values to copy from stack A.
 */
static void	fill_values(t_node *stack, int *vals, int size)
{
	t_node	*cur;
	int		i;

	cur = stack;
	i = 0;
	while (i < size && cur)
	{
		vals[i] = cur->value;
		cur = cur->bottom;
		i++;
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
static int	rank_of(int *vals, int size, int value)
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

/**
 * @brief Assigns each node in stack A its 0-based rank in node->helper.
 *
 * Copies all values of stack A into an array and sorts it with qsort. Then
 * walks through stack A again and stores the rank of each node's value in
 * node->helper, using rank_of for the lookup. Rank 0 is the smallest value,
 * size - 1 the largest. Stack A keeps its order and values. If memory for
 * the temporary array cannot be allocated, the function returns without
 * setting any ranks.
 *
 * @param stack Pointer to the top node of stack A.
 * @param size Total number of elements in stack A.
 */
static void	normalize_stack(t_node *stack, int size)
{
	t_node	*cur;
	int		*vals;
	int		i;

	if (!stack || size <= 0)
		return ;
	vals = malloc(sizeof(int) * size);
	if (!vals)
		return ;
	fill_values(stack, vals, size);
	qsort(vals, size, sizeof(int), cmp_int);
	cur = stack;
	i = 0;
	while (i < size && cur)
	{
		cur->helper = rank_of(vals, size, cur->value);
		cur = cur->bottom;
		i++;
	}
	free(vals);
}

/**
 * @brief Sorts stack A in ascending order using the medium (range) strategy.
 *
 * Normalizes stack A into rank indices, distributes elements onto stack B
 * via a sliding window, and repeatedly pushes the maximum element back to A.
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
void	sort_medium(t_mode *mode)
{
	int	size;

	size = mode->size_a;
	if (size <= 1)
		return ;
	normalize_stack(mode->head_a, size);
	push_window_to_b(mode, get_range(size));
	while (mode->head_b != NULL)
	{
		rotate_b_to_pos(mode, find_max_pos_b(mode));
		pa(mode);
	}
}
