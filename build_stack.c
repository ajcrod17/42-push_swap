/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_stack.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 12:17:29 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 11:15:09 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Find the highest unindexed node;
//Treats INT_MIN specially: if a node is INT_MIN and unindexed, it assigns
// index 1 immediately (so it won’t be skipped in max searches).
//Returns 1 when a new max is found so caller can restart the scan from head.
static int	update_max(t_stack *curr, t_stack **max_node, int *max_nbr)
{
	if (curr->nbr == INT_MIN && curr->index == 0)
		curr->index = 1;
	if (curr->nbr > *max_nbr && curr->index == 0)
	{
		*max_nbr = curr->nbr;
		*max_node = curr;
		return (1);
	}
	return (0);
}

//The calc_index function assigns ranking indices to stack nodes based on their
//values. The smallest value gets index 1 and the largest gets index size.
//The algorithm used is Selection Sort: Selection - You scan through all
//unindexed elements to find the maximum; Assignment - Assign it a rank/index:
//Repeat - Do this for all elements.
void	calc_index(t_stack *stack, int size)
{
	t_stack	*curr;
	t_stack	*max_node;
	int		max_nbr;
	int		index;

	index = size;
	while (size--)
	{
		max_nbr = INT_MIN;
		curr = stack;
		max_node = NULL;
		while (curr)
		{
			if (update_max(curr, &max_node, &max_nbr))
				curr = stack;
			else
				curr = curr->next;
		}
		if (max_node)
			max_node->index = index--;
	}
}

//Local strlen to avoid clashing with get_next_line utils; limited to this file.
static size_t	str_len(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

//Validates a number string and creates a node for it.
//Returns the newly created node.
static t_stack	*validate_and_create(char *str, t_stack **sta)
{
	long int	n;
	t_stack		*node;

	n = ft_atoi(str);
	if (n < INT_MIN || n > INT_MAX || str_len(str) > 11)
		error_exit(sta, NULL);
	node = new_node((int)n);
	if (!node)
		error_exit(sta, NULL);
	return (node);
}

//Builds the entire stack from an array of number strings
t_stack	*build_stack(char **numbers)
{
	t_stack	*sta;
	int		i;
	t_stack	*node;

	sta = NULL;
	i = 0;
	while (numbers[i])
	{
		node = validate_and_create(numbers[i], &sta);
		if (i == 0)
			sta = node;
		else
			add_at_end(&sta, node);
		i++;
	}
	return (sta);
}
