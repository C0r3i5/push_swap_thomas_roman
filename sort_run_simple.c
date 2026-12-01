/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_run_simple.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rulrich <rulrich@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 22:51:46 by twalter           #+#    #+#             */
/*   Updated: 2026/12/01 09:11:11 by rulrich          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Selbst fuer nur 3 Zahlen drehte der alte Bubble Sort den kompletten
**   Stapel mehrfach im Kreis (bis zu 8 Operationen statt maximal 2).
** - In der 42-Eval ist bei 3 Zahlen oft bei 2-3 Operationen Schluss.
**
** [VORTEILE - NEU (sort_three)]:
** - Prueft direkt die 5 unsortierten Permutationen von 3 Elementen.
** - Sortiert jeden 3er-Stapel garantiert in maximal 2 Operationen.
** - Wird am Ende auch als Basis-Fall fuer 5 Zahlen wiederverwendet, sodass
**   5 Zahlen immer in hoechstens 10 Operationen sortiert sind (Limit: 12).
*/

/**
 * @brief Sorts a stack of exactly three elements in ascending order.
 *
 * Evaluates the relative order of the top three nodes on stack A and applies
 * the minimal sequence of sa, ra, and rra operations (at most 2 moves).
 *
 * @param mode Pointer to the main program structure holding both stacks.
 */
static void	sort_three(t_mode *mode)
{
	int	a;
	int	b;
	int	c;

	a = mode->head_a->value;
	b = mode->head_a->bottom->value;
	c = mode->head_a->bottom->bottom->value;
	if (a > b && b < c && a < c)
		sa(mode);
	else if (a > b && b > c)
	{
		sa(mode);
		rra(mode);
	}
	else if (a > b && b < c && a > c)
		ra(mode);
	else if (a < b && b > c && a < c)
	{
		sa(mode);
		ra(mode);
	}
	else if (a < b && b > c && a > c)
		rra(mode);
}

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Keine Positionsbestimmung: Der Algorithmus wusste nicht, wo kleine oder
**   grosse Zahlen liegen, und musste blind jedes Nachbarpaar vergleichen.
**
** [VORTEILE - NEU (find_min_pos_a)]:
** - Durchlaeuft Stack A nur lesend im Speicher (0 Stack-Operationen!) und
**   liefert den exakten 0-basierten Index der kleinsten Zahl zurueck.
*/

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

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Nutzte ausschliesslich Vorwaerts-Rotationen (ra): Lag eine Zahl ganz
**   unten, musste sie durch den kompletten Stapel nach oben gedreht werden.
** - Stack B blieb komplett ungenutzt, wodurch bereits sortierte Zahlen in A
**   immer wieder mitgedreht werden mussten.
**
** [VORTEILE - NEU (push_min_to_b)]:
** - Kuerzester Weg: Liegt das Minimum in der oberen Haelfte (pos <= size_a / 2),
**   wird vorwaerts gedreht (ra); liegt es unten, wird rueckwaerts gedreht (rra).
** - Lagert das Minimum sofort per pb nach Stack B aus: Stack A wird mit jedem
**   Schritt kleiner und nachfolgende Suchen brauchen immer weniger Rotationen.
*/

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

/*
** [NACHTEILE - ALT (Bubble Sort)]:
** - Alter Code (Bubble Sort auf Stack A):
**   while (++count_array_loop1 < mode->size_a - 1)
**   {
**       ...
**       while (++count_array_loop2 < mode->size_a - 1)
**       {
**           if (mode->head_a->value > mode->head_a->bottom->value)
**               sa(mode);
**           ra(mode);
**       }
**       ra(mode);
**   }
** - Verbrauchte ~8 Ops bei 3 Zahlen, ~28 Ops bei 5 Zahlen und ~13.500 Ops
**   bei 100 Zahlen.
** - Bug-Risiko bei size_a == 0: 'mode->size_a - 1' erzeugt bei size_t einen
**   Integer-Underflow (SIZE_MAX) und fuehrt zur Endlosschleife.
**
** [VORTEILE - NEU (Selection Sort / Min-Extraction)]:
** - Drueckt die Operationen um ~90 % (3 Zahlen: max. 2 Ops | 5 Zahlen:
**   max. 10 Ops | 100 Zahlen: ca. 1.400 Ops).
** - Sicherer Guard 'if (!mode || mode->size_a <= 1)' verhindert Underflows.
** - Da die kleinsten Zahlen zuerst auf Stack B gepusht werden, liegen sie dort
**   absteigend (groesste oben) und koennen am Ende ohne Rotationen mit pa
**   direkt sortiert nach A zurueckgeschoben werden.
**
** [NACHTEIL / GRENZE DER NEUEN LOESUNG]:
** - Bleibt mathematisch ein O(n^2)-Algorithmus (pro Element einmal suchen und
**   rotieren). Fuer <= 100 Zahlen und 42-Simple-Benchmarks ideal, aber fuer
**   500 Zahlen (~32.000 Ops) zu langsam -> dort muss sort_medium greifen.
*/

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
	if (!mode || mode->size_a <= 1)
		return ;
	if (mode->size_a == 2)
	{
		if (mode->head_a->value > mode->head_a->bottom->value)
			sa(mode);
		return ;
	}
	while (mode->size_a > 3)
		push_min_to_b(mode);
	sort_three(mode);
	while (mode->size_b > 0)
		pa(mode);
}
