/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 20:00:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 12:19:06 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"
#include "get_next_line.h"

//Check if line matches an allowed opcode.
static int	is_valid_op(char *line)
{
	char	*ops[11];
	int		i;

	ops[0] = "sa";
	ops[1] = "sb";
	ops[2] = "ss";
	ops[3] = "pa";
	ops[4] = "pb";
	ops[5] = "ra";
	ops[6] = "rb";
	ops[7] = "rr";
	ops[8] = "rra";
	ops[9] = "rrb";
	ops[10] = "rrr";
	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	line[i] = '\0';
	i = 0;
	while (i < 11)
		if (ft_strcmp(line, ops[i++]) == 0)
			return (1);
	return (0);
}

//Execute a single parsed operation line on stacks a and b.
static void	apply_operation(t_stack **a, t_stack **b, char *line)
{
	if (!line || !line[0])
		return ;
	if (line[0] == 's' && line[1] == 'a')
		swap_push_mvs(a, NULL, "sa", 0);
	else if (line[0] == 's' && line[1] == 'b')
		swap_push_mvs(NULL, b, "sb", 0);
	else if (line[0] == 's' && line[1] == 's')
		(swap_push_mvs(a, NULL, "sa", 0), swap_push_mvs(NULL, b, "sb", 0));
	else if (line[0] == 'p' && line[1] == 'a')
		swap_push_mvs(a, b, "pa", 0);
	else if (line[0] == 'p' && line[1] == 'b')
		swap_push_mvs(a, b, "pb", 0);
	else if (line[0] == 'r' && line[1] == 'a')
		rotate_mvs(a, NULL, "ra", 0);
	else if (line[0] == 'r' && line[1] == 'b')
		rotate_mvs(NULL, b, "rb", 0);
	else if (line[0] == 'r' && line[1] == 'r' && line[2] == 'a')
		rotate_mvs(a, NULL, "rra", 0);
	else if (line[0] == 'r' && line[1] == 'r' && line[2] == 'b')
		rotate_mvs(NULL, b, "rrb", 0);
	else if (line[0] == 'r' && line[1] == 'r' && line[2] == 'r')
		(rotate_mvs(a, NULL, "rra", 0), rotate_mvs(NULL, b, "rrb", 0));
	else if (line[0] == 'r' && line[1] == 'r')
		rotate_mvs(a, b, "rr", 0);
}

//Read operations from stdin and apply them; return 0 on invalid op.
static int	process_operations(t_stack **a, t_stack **b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!is_valid_op(line))
			return (free(line), 0);
		apply_operation(a, b, line);
		free(line);
		line = get_next_line(0);
	}
	return (1);
}

//Parse argv into stack a, initialize empty stack b; return 0 on error.
static int	init_stacks(int argc, char **argv, t_stack **a, t_stack **b)
{
	char	**numbers;

	if (argc < 2)
		return (0);
	*b = NULL;
	numbers = check_input(argv);
	if (!numbers)
		return (write(2, "Error\n", 6), 0);
	*a = build_stack(numbers);
	free_array(numbers);
	if (!*a)
		return (write(2, "Error\n", 6), 0);
	return (1);
}

//Checker entry: build stacks, run ops, then print OK/KO or Error.
int	main(int argc, char **argv)
{
	t_stack	*a;
	t_stack	*b;

	if (!init_stacks(argc, argv, &a, &b))
		return (1);
	if (!process_operations(&a, &b))
	{
		free_stack(&a);
		free_stack(&b);
		return (write(2, "Error\n", 6), 1);
	}
	if (is_sorted(a) && !b)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&a);
	free_stack(&b);
	return (0);
}
