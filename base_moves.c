/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   base_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 15:57:53 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/25 21:33:13 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Finds the largest index value in the linked list t_stack.
static int	max_index(t_stack *stack)
{
	int		max_ind;
	t_stack	*curr;

	max_ind = stack->index;
	curr = stack;
	while (curr)
	{
		if (curr->index > max_ind)
			max_ind = curr->index;
		curr = curr->next;
	}
	return (max_ind);
}

//Swaps the values (nbr) and indices of the first two nodes in a stack.
//Doesn't change the list structure or head pointer only the data in the nodes. 
static void	swap(t_stack *head)
{
	int	tmp;

	if (!head || !head->next)
		return ;
	tmp = head->nbr;
	head->nbr = head->next->nbr;
	head->next->nbr = tmp;
	tmp = head->index;
	head->index = head->next->index;
	head->next->index = tmp;
}

//Moves the top node from source stack head1 and pushes it to head2.
//Uses double pointers so it can update both stack head pointers in place.
static void	push(t_stack **head1, t_stack **head2)
{
	t_stack	*tmp;

	if (!head1 || !*head1)
		return ;
	tmp = (*head1)->next;
	(*head1)->next = *head2;
	*head2 = *head1;
	*head1 = tmp;
}

//Calls swap and push operations (sa, sb, ss, pa, pb) with optional printing.
void	swap_push_mvs(t_stack **sta, t_stack **stb, char *operation, int print)
{
	if (ft_strcmp(operation, "sa") == 0 && sta && *sta)
		swap(*sta);
	else if (ft_strcmp(operation, "sb") == 0 && stb && *stb)
		swap(*stb);
	else if (ft_strcmp(operation, "ss") == 0)
	{
		if (sta && *sta)
			swap(*sta);
		if (stb && *stb)
			swap(*stb);
	}
	if (ft_strcmp(operation, "pa") == 0 && stb && *stb)
		push(stb, sta);
	else if (ft_strcmp(operation, "pb") == 0 && sta && *sta)
		push(sta, stb);
	if (print)
	{
		ft_putstr(operation);
		ft_putstr("\n");
	}
}

//Hardcoded efficient sort 3 numbers by positioning the largest at the bottom
//and ensuring the top two are in order.
void	sort_three(t_stack **st, int print)
{
	int	max_ind;

	if (is_sorted(*st))
		return ;
	max_ind = max_index(*st);
	if ((*st)->index == max_ind)
		rotate_mvs(st, NULL, "ra", print);
	else if ((*st)->next->index == max_ind)
		rotate_mvs(st, NULL, "rra", print);
	if ((*st)->index > (*st)->next->index)
		swap_push_mvs(st, NULL, "sa", print);
}
