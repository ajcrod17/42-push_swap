/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 20:00:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 11:42:39 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

//Return 1 if the stack is sorted in ascending order, else 0.
int	is_sorted(t_stack *stack)
{
	t_stack	*s;

	s = stack;
	while (s && s->next)
	{
		if (s->nbr > s->next->nbr)
			return (0);
		s = s->next;
	}
	return (1);
}
