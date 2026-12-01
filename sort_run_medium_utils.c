/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_medium_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 09:40:36 by rulrich           #+#    #+#             */
/*   Updated: 2026/12/01 09:40:50 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
