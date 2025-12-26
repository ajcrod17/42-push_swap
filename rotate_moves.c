/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_moves.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 11:21:31 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/26 09:18:50 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//rev_rot performs the "reverse rotate" move: it takes the last node (bottom)
//and moves it to the top.
static void	rev_rot(t_stack **top)
{
	t_stack	*prev_bottom;
	t_stack	*new_bottom;

	if (!top || !*top || !(*top)->next)
		return ;
	prev_bottom = *top;
	while (prev_bottom->next)
		prev_bottom = prev_bottom->next;
	new_bottom = *top;
	while (new_bottom->next->next)
		new_bottom = new_bottom->next;
	prev_bottom->next = *top;
	*top = prev_bottom;
	new_bottom->next = NULL;
}

//rot performs the “rotate” move on a stack: it takes the first node (top) and
//moves it to the bottom.
static void	rot(t_stack **top)
{
	t_stack	*prev_top;
	t_stack	*bottom;

	if (!top || !*top || !(*top)->next)
		return ;
	prev_top = *top;
	*top = (*top)->next;
	bottom = *top;
	while (bottom->next)
		bottom = bottom->next;
	prev_top->next = NULL;
	bottom->next = prev_top;
}

//Execute forward rotate operations (ra, rb, rr) with null checks.
static void	do_rotate(t_stack **sta, t_stack **stb, char *op)
{
	if (ft_strcmp(op, "ra") == 0 && sta && *sta)
		rot(sta);
	else if (ft_strcmp(op, "rb") == 0 && stb && *stb)
		rot(stb);
	else if (ft_strcmp(op, "rr") == 0)
	{
		if (sta && *sta)
			rot(sta);
		if (stb && *stb)
			rot(stb);
	}
}

//Execute reverse rotate operations (rra, rrb, rrr) with null checks.
static void	do_reverse_rotate(t_stack **sta, t_stack **stb, char *op)
{
	if (ft_strcmp(op, "rra") == 0 && sta && *sta)
		rev_rot(sta);
	else if (ft_strcmp(op, "rrb") == 0 && stb && *stb)
		rev_rot(stb);
	else if (ft_strcmp(op, "rrr") == 0)
	{
		if (sta && *sta)
			rev_rot(sta);
		if (stb && *stb)
			rev_rot(stb);
	}
}

//Call rotate operation and optionally print it.
void	rotate_mvs(t_stack **sta, t_stack **stb, char *operation, int print)
{
	do_rotate(sta, stb, operation);
	do_reverse_rotate(sta, stb, operation);
	if (print)
	{
		ft_putstr(operation);
		ft_putstr("\n");
	}
}
