/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_sort_calcs.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 11:19:58 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/19 15:55:34 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Calculates the cost (number of moves) to bring each B element and its target
// position in A to the top of their respective stacks.
void	moves_to_top(t_stack **sta, t_stack **stb)
{
	t_stack	*a;
	t_stack	*b;
	int		size_a;
	int		size_b;

	a = *sta;
	b = *stb;
	size_a = stack_size(a);
	size_b = stack_size(b);
	while (b)
	{
		b->mv_b = b->position;
		if (b->position > size_b / 2)
			b->mv_b = (size_b - b->position) * -1;
		b->mv_a = b->target;
		if (b->target > size_a / 2)
			b->mv_a = (size_a - b->target) * -1;
		b = b->next;
	}
}

//Finds the position in stack A where a B node should be inserted to maintain
// sorted order.
//Searches A for the smallest value that's larger than b_index, if not found,
// returns the smallest index in A (for later wrap-around).
int	get_a_target(t_stack **sta, int b_index, int smallest_bigger, int a_spot)
{
	t_stack	*a;
	int		min_index;
	int		min_pos;

	a = *sta;
	min_index = INT_MAX;
	while (a)
	{
		if (a->index < min_index)
		{
			min_index = a->index;
			min_pos = a->position;
		}
		if (a->index > b_index && a->index < smallest_bigger)
		{
			smallest_bigger = a->index;
			a_spot = a->position;
		}
		a = a->next;
	}
	if (smallest_bigger != INT_MAX)
		return (a_spot);
	return (min_pos);
}

//Recompute the position field for all nodes
//Position is the distance from the head (0=top, 1=second, etc.)
void	calc_positions(t_stack **stack)
{
	t_stack	*st;
	int		i;

	st = *stack;
	i = 0;
	while (st)
	{
		st->position = i;
		st = st->next;
		i++;
	}
}

//The target_in_a function determines where each element in stack B should
//be inserted into stack A to maintain sorted order.
void	target_in_a(t_stack **sta, t_stack **stb)
{
	t_stack	*b;
	int		a_spot;

	b = *stb;
	calc_positions(sta);
	calc_positions(stb);
	a_spot = 0;
	while (b)
	{
		a_spot = get_a_target(sta, b->index, INT_MAX, a_spot);
		b->target = a_spot;
		b = b->next;
	}
}
