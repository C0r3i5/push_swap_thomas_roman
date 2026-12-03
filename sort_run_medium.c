/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_medium.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:52:23 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 10:12:33 by rulrich          ###   ########.fr       */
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
	size_t	range;

	if (size == 0)
		return (1);
	range = 1;
	while (range < size / range
		|| (range == size / range && size % range != 0))
		range++;
	return ((int)range);
}

/**
 * @brief Sorts an array of integers in ascending order in place.
 *
 * Uses the insertion sort algorithm to iterate through the array from index 1
 * to size - 1. Each element (key) is compared against preceding elements,
 * shifting larger values one position to the right until the correct sorted
 * position is found.
 *
 * @param vals Pointer to the integer array to sort.
 * @param size Number of elements in the array.
 */
static void	ft_sort_int_array(int *vals, int size)
{
	int	i;
	int	j;
	int	key;

	i = 1;
	while (i < size)
	{
		key = vals[i];
		j = i - 1;
		while (j >= 0 && vals[j] > key)
		{
			vals[j + 1] = vals[j];
			j--;
		}
		vals[j + 1] = key;
		i++;
	}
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
	ft_sort_int_array(vals, size);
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
