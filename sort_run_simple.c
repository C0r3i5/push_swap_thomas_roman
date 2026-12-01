/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twalter <twalter@student.42heilbronn.de>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:51:46 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 08:26:31 by twalter          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include	"push_swap.h"

/// @brief Find the position of the smallest value in stack a
/// @param mode Program configuration and operation counters
/// @return Zero-based index of the minimum node in stack a
static size_t	find_min_pos(t_mode *mode)
{
	t_node	*cur;
	int		min_val;
	size_t	min_pos;
	size_t	i;

	cur = mode->head_a;
	min_val = cur->value;
	min_pos = 0;
	i = 0;
	while (i < mode->size_a)
	{
		if (cur->value < min_val)
		{
			min_val = cur->value;
			min_pos = i;
		}
		cur = cur->bottom;
		i++;
	}
	return (min_pos);
}
/// @brief Keep an ascending sequence in stack a and push outliers to stack b
/// @param mode Program configuration and operation counters
static void	push_outliers(t_mode *mode)
{
	size_t	count;
	size_t	i;
	int		max_kept;

	count = mode->size_a;
	max_kept = mode->head_a->value;
	ra(mode);
	i = 1;
	while (i < count)
	{
		if (mode->head_a->value > max_kept)
		{
			max_kept = mode->head_a->value;
			ra(mode);
		}
		else
			pb(mode);
		i++;
	}
}

/// @brief Sort stack a using an O(n^2) insertion sort adaptation
/// @param mode Program configuration and operation counters
void	sort_simple(t_mode *mode)
{
	if (mode->size_a < 2)
		return ;
	push_outliers(mode);
	while (mode->size_b > 0)
	{
		rotate_to_pos(mode, find_insert_pos(mode, mode->head_b->value));
		pa(mode);
	}
	rotate_to_pos(mode, find_min_pos(mode));
}