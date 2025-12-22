/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_sort_do.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 16:00:56 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 12:11:27 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_both(t_stack **sta, t_stack **stb, int *mv_a, int *mv_b)
{
	while (*mv_a < 0 && *mv_b < 0)
	{
		(*mv_a)++;
		(*mv_b)++;
		rotate_mvs(sta, stb, "rrr", 1);
	}
}

static void	rotate_both(t_stack **sta, t_stack **stb, int *mv_a, int *mv_b)
{
	while (*mv_a > 0 && *mv_b > 0)
	{
		(*mv_a)--;
		(*mv_b)--;
		rotate_mvs(sta, stb, "rr", 1);
	}
}

static void	rotate_stack(t_stack **sta, t_stack **stb, int *mv, int is_a)
{
	while (*mv)
	{
		if (*mv > 0)
		{
			if (is_a)
				rotate_mvs(sta, stb, "ra", 1);
			else
				rotate_mvs(sta, stb, "rb", 1);
			(*mv)--;
		}
		else if (*mv < 0)
		{
			if (is_a)
				rotate_mvs(sta, stb, "rra", 1);
			else
				rotate_mvs(sta, stb, "rrb", 1);
			(*mv)++;
		}
	}
}

//Calculates the post-optimization cost by considering stack A and B rotating
// in the same direction.
static int	get_real_cost(int mv_a, int mv_b)
{
	int	abs_a;
	int	abs_b;

	abs_a = absolute(mv_a);
	abs_b = absolute(mv_b);
	if ((mv_a > 0 && mv_b > 0) || (mv_a < 0 && mv_b < 0))
	{
		if (abs_a > abs_b)
			return (abs_a);
		return (abs_b);
	}
	return (abs_a + abs_b);
}

//The optimize_moves function finds the element in stack B that requires the
// fewest total moves to push back to stack A, then if A and B move in the
// same direction optimizes and executes those moves.
void	optimize_moves(t_stack **sta, t_stack **stb)
{
	t_stack	*b;
	int		less_moves;
	int		mv_a;
	int		mv_b;

	b = *stb;
	less_moves = INT_MAX;
	while (b)
	{
		if (get_real_cost(b->mv_a, b->mv_b) < less_moves)
		{
			less_moves = get_real_cost(b->mv_a, b->mv_b);
			mv_a = b->mv_a;
			mv_b = b->mv_b;
		}
		b = b->next;
	}
	if (mv_a < 0 && mv_b < 0)
		reverse_both(sta, stb, &mv_a, &mv_b);
	else if (mv_a > 0 && mv_b > 0)
		rotate_both(sta, stb, &mv_a, &mv_b);
	rotate_stack(sta, NULL, &mv_a, 1);
	rotate_stack(NULL, stb, &mv_b, 0);
	swap_push_mvs(sta, stb, "pa", 1);
}
