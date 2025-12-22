/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/21 17:59:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/21 18:32:57 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*new_node(int n)
{
	t_stack	*new;

	new = (t_stack *)malloc(sizeof(t_stack));
	if (!new)
		return (NULL);
	new->nbr = n;
	new->index = 0;
	new->position = -1;
	new->target = -1;
	new->mv_a = -1;
	new->mv_b = -1;
	new->next = NULL;
	return (new);
}

//Appends a node to the end.
void	add_at_end(t_stack **stack, t_stack *new)
{
	t_stack	*st_curr;

	if (!new)
		return ;
	if (!*stack)
		*stack = new;
	else
	{
		st_curr = *stack;
		while (st_curr->next)
			st_curr = st_curr->next;
		st_curr->next = new;
	}
}
