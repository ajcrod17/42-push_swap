/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acaldeir <acaldeir@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 12:30:00 by acaldeir          #+#    #+#             */
/*   Updated: 2025/12/21 15:51:50 by acaldeir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

//Extracts a single word from a string, starting at position *i up to len.
//Updates *i: leaves the index positioned after the word (at next whitespace
// or end of string) for the next call. Returns the string "word".
static char	*extract_word(char *str, int *i)
{
	int		start;
	int		len;
	char	*word;
	int		j;

	while (str[*i] && (str[*i] == ' ' || str[*i] == '\t'))
		(*i)++;
	start = *i;
	len = 0;
	while (str[*i] && str[*i] != ' ' && str[*i] != '\t')
	{
		(*i)++;
		len++;
	}
	word = malloc(len + 1);
	if (!word)
		return (NULL);
	j = 0;
	while (j < len)
		word[j++] = str[start++];
	word[j] = '\0';
	return (word);
}

static void	cleanup_split(char **words, int j)
{
	while (j > 0)
		free(words[--j]);
	free(words);
}

//Splits a single argument string into an array of individual number words.
//Error handling: if extraction fails, cleans up all partially allocated
// words and returns NULL.
//If there aren't any errors returns NULL-terminated array of word strings.
char	**split_args(char *str)
{
	char	**words;
	int		word_count;
	int		i;
	int		j;

	word_count = count_words(str);
	words = malloc(sizeof(char *) * (word_count + 1));
	if (!words)
		return (NULL);
	i = 0;
	j = 0;
	while (j < word_count)
	{
		words[j] = extract_word(str, &i);
		if (!words[j])
		{
			cleanup_split(words, j);
			return (NULL);
		}
		j++;
	}
	words[j] = NULL;
	return (words);
}

//The remove_zeros function normalizes a number string by removing leading
//zeros while preserving the sign.
//Two-pointer technique: i reads ahead, j writes behind
char	*remove_zeros(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i] == '0')
		i++;
	if (!str[i])
	{
		str[0] = '0';
		str[1] = '\0';
		return (str);
	}
	if (str[0] == '-')
		str[j++] = '-';
	while (str[i])
		str[j++] = str[i++];
	str[j] = '\0';
	return (str);
}
