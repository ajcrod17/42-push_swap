/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 12:57:59 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 13:02:16 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_stack *stack)
{
	t_stack	*s;

	s = stack;
	while (s->next)
	{
		if (s->nbr > s->next->nbr)
			return (0);
		s = s->next;
	}
	return (1);
}

//Calls the appropriate sorting routine based on stack size.
static void	push_swap(t_stack **sta, t_stack **stb, int size)
{
	if (size == 2 && !is_sorted(*sta))
		swap_push_mvs(sta, NULL, "sa", 1);
	else if (size == 3)
		sort_three(sta, 1);
	else if (size > 3 && !is_sorted(*sta))
		turk_sort(sta, stb);
}

//Main entry point: validates input, builds stack, assigns indices, and sorts.
int	main(int ac, char **av)
{
	int		size;
	char	**numbers;
	t_stack	*sta;
	t_stack	*stb;

	if (ac < 2)
		return (0);
	numbers = check_input(av);
	if (!numbers)
		error_exit(NULL, NULL);
	if (!numbers[0])
	{
		free(numbers);
		return (0);
	}
	sta = build_stack(numbers);
	free_array(numbers);
	size = stack_size(sta);
	stb = NULL;
	calc_index(sta, size);
	push_swap(&sta, &stb, size);
	free_stack(&sta);
	free_stack(&stb);
	return (0);
}
