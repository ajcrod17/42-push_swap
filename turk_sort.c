/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_sort.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 12:33:59 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 12:09:11 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_size(t_stack *stack)
{
	int		size;
	t_stack	*curr;

	size = 0;
	curr = stack;
	while (curr)
	{
		size++;
		curr = curr->next;
	}
	return (size);
}

int	get_lower_position(t_stack **st)
{
	t_stack	*s;
	int		low_index;
	int		low_position;

	s = *st;
	low_index = INT_MAX;
	calc_positions(st);
	low_position = s->position;
	while (s)
	{
		if (s->index < low_index)
		{
			low_index = s->index;
			low_position = s->position;
		}
		s = s->next;
	}
	return (low_position);
}

static void	last_rotates(t_stack **sta)
{
	int	size;
	int	lower_position;

	size = stack_size(*sta);
	lower_position = get_lower_position(sta);
	if (lower_position > size / 2)
	{
		while (lower_position++ < size)
			rotate_mvs(sta, NULL, "rra", 1);
	}
	else
	{
		while (lower_position--)
			rotate_mvs(sta, NULL, "ra", 1);
	}
}

//push2b_leave3 is the first phase of the Turk sort: it pushes half
//of stack A to stack B, leaving only 3 elements in A to sort.
// It's a “median partition pre‑sort”.
static void	push2b_leave3(t_stack **sta, t_stack **stb)
{
	int	size;
	int	pushed;
	int	i;

	size = stack_size(*sta);
	pushed = 0;
	i = 0;
	while (size > 6 && i < size && pushed < size / 2)
	{
		if ((*sta)->index <= size / 2)
		{
			swap_push_mvs(sta, stb, "pb", 1);
			pushed++;
		}
		else
			rotate_mvs(sta, NULL, "ra", 1);
		i++;
	}
	while (size - pushed > 3)
	{
		swap_push_mvs(sta, stb, "pb", 1);
		pushed++;
	}
	sort_three(sta, 1);
}

//Pushes all elements except 3 to B with a “median partition pre‑sort”.
//Finds insertion point to move back to A.
//Cals moves to bring the chosen B node and its target A spot to the top.
//Greedy insertion: picks the B node with the lowest total move cost.
//Final rotations align A to fully sorted order.
void	turk_sort(t_stack **sta, t_stack **stb)
{
	push2b_leave3(sta, stb);
	while (*stb)
	{
		target_in_a(sta, stb);
		moves_to_top(sta, stb);
		optimize_moves(sta, stb);
	}
	if (!is_sorted(*sta))
		last_rotates(sta);
}
