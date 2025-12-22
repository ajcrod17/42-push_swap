/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 14:30:07 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/22 12:09:11 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef struct s_stack
{
	int				nbr;
	int				index;
	int				position;
	int				target;
	int				mv_a;
	int				mv_b;
	struct s_stack	*next;
}	t_stack;

/* parse.c */
char		**check_input(char **av);

/* parse_utils.c */
int			ft_strcmp(char *s1, char *s2);
void		free_array(char **arr);
int			count_words(char *str);
int			is_digit(char *str);
int			is_repeated(char **arr);

/* parse_split.c */
char		**split_args(char *str);
char		*remove_zeros(char *str);

/* build_stack.c - update_max, calc_index, validate_and_create, build_stack */
void		calc_index(t_stack *stack, int size);
t_stack		*build_stack(char **numbers);

/* stack_utils.c */
t_stack		*new_node(int n);
void		add_at_end(t_stack **stack, t_stack *new);

/* push_swap_utils.c */
void		ft_putstr(char *str);
void		free_stack(t_stack **lst);
void		error_exit(t_stack **a, t_stack **b);
int			absolute(int n);
long int	ft_atoi(const char *s);

/* base_moves.c */
void			swap_push_mvs(t_stack **sta, t_stack **stb,
				char *operation, int print);
void			sort_three(t_stack **st, int print);

/* rotate_moves.c */
void			rotate_mvs(t_stack **sta, t_stack **stb, char *operation,
				int print);

/* push_swap.c */
int			is_sorted(t_stack *stack);

/* turk_sort.c */
int			stack_size(t_stack *stack);
int			get_lower_position(t_stack **st);
void		turk_sort(t_stack **sta, t_stack **stb);

/* turk_sort_calcs.c */
void		moves_to_top(t_stack **sta, t_stack **stb);
int			get_a_target(t_stack **sta, int b_index, int sb, int a_spot);
void		calc_positions(t_stack **stack);
void		target_in_a(t_stack **sta, t_stack **stb);

/* turk_sort_do.c */
void		optimize_moves(t_stack **sta, t_stack **stb);

#endif