/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 11:17:16 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/21 16:10:13 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	has_zero(char *str)
{
	if (str[0] == '0')
		return (1);
	if ((str[0] == '+' || str[0] == '-') && str[1] == '0')
		return (1);
	return (0);
}

static void	free_split_tail(char **split, int idx)
{
	while (split[idx])
		free(split[idx++]);
	free(split);
}

//Validates and appends all words from a split array into the main all_numbers
// collection.
//Frees the split array itself (not the strings, since they're now referenced
// in all_numbers) and returns 1 on success, 0 on validation failure.
static int	append_split(char **split, char **all_numbers, int *j)
{
	int	k;

	k = 0;
	while (split[k])
	{
		if (!is_digit(split[k]))
			return (free_split_tail(split, k), 0);
		if (has_zero(split[k]))
			split[k] = remove_zeros(split[k]);
		all_numbers[(*j)++] = split[k];
		k++;
	}
	free(split);
	return (1);
}

//Takes command-line arguments (av) and flattens them into a single array of
// validated number strings (all_numbers).
// Returns the count of numbers collected, or 0 on error.
static int	collect_numbers(char **av, char **all_numbers)
{
	char	**split;
	int		i;
	int		j;

	i = 1;
	j = 0;
	while (av[i])
	{
		split = split_args(av[i]);
		if (!split)
			return (0);
		if (!append_split(split, all_numbers, &j))
			return (0);
		i++;
	}
	all_numbers[j] = NULL;
	return (j);
}

//The check_input function validates all command-line arguments and returns a
//flattened array of validated numbers (or NULL on error).
char	**check_input(char **av)
{
	char	**all_numbers;
	int		total_count;
	int		i;

	total_count = 0;
	i = 1;
	while (av[i])
		total_count += count_words(av[i++]);
	all_numbers = malloc(sizeof(char *) * (total_count + 1));
	if (!all_numbers)
		return (NULL);
	i = 0;
	while (i <= total_count)
		all_numbers[i++] = NULL;
	if (total_count == 0)
		return (all_numbers);
	if (collect_numbers(av, all_numbers) && !is_repeated(all_numbers))
		return (all_numbers);
	i = 0;
	while (all_numbers[i])
		free(all_numbers[i++]);
	free(all_numbers);
	return (NULL);
}
