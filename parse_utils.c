/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:30:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/21 16:43:26 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Compares two number strings while normalizing their signs, meaning that skips
// leading + in one string if the other doesn't have it.
//Returns 0 if strings are equal; Negative if s1 < s2; Positive if s1 > s2
int	ft_strcmp(char *s1, char *s2)
{
	if (*s1 == '+')
	{
		if (*s2 != '+')
			s1++;
	}
	else
	{
		if (*s2 == '+')
			s2++;
	}
	while (*s1 == *s2 && *s1)
	{
		s1++;
		s2++;
	}
	return (*s1 - *s2);
}

void	free_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

int	count_words(char *str)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*str)
	{
		if (*str == ' ' || *str == '\t')
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			count++;
		}
		str++;
	}
	return (count);
}

int	is_digit(char *str)
{
	int	has_digit;

	if (!*str)
		return (0);
	has_digit = 0;
	if (*str == '+' || *str == '-')
		str++;
	if (!*str)
		return (0);
	while (*str >= '0' && *str <= '9')
	{
		has_digit = 1;
		str++;
	}
	if (*str)
		return (0);
	return (has_digit);
}

//Checks if any number appears more than once in the array.
//Uses ft_strcmp: custom comparison that handles signs correctly (treats "42"
// and "+42" as equal).
//Returns 1 as soon as a duplicate is found or 0 if no duplicates exist.
int	is_repeated(char **arr)
{
	int	i;
	int	j;

	i = 0;
	while (arr[i])
	{
		j = i + 1;
		while (arr[j])
		{
			if (ft_strcmp(arr[i], arr[j]) == 0)
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
