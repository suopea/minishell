/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 17:42:51 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 14:59:01 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void		turn_next_word_into_token(char *str, size_t *i);
static size_t	word_length(char *str);

int	tokenize(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !*str)
		return (SUCCESS);
	while (i < ft_strlen(str) && !get_data()->error)	
		turn_next_word_into_token(str, &i);
	return (SUCCESS);
}

static void	turn_next_word_into_token(char *str, size_t *i) // todo error
{
	while (is_blank(str[*i]))
		*i += 1;
	if (!str[*i])
		return ;
	if (is_operator(str[*i]))
	{
		if (str[*i] == str[*i + 1])
			append_token_and_add_text(str, i, 2);
		else
			append_token_and_add_text(str, i, 1);
	}
	else
		append_token_and_add_text(str, i, word_length(str + *i));
}

static size_t	word_length(char *str)
{
	int		i;
	char	inside_quotes;

	i = 0;
	inside_quotes = 0;
	while (str[i])
	{
		if (inside_quotes)
		{
			if (str[i] == inside_quotes)
				inside_quotes = 0;
		}
		else
		{
			if (is_blank(str[i]) || is_operator(str[i]))
				return (i);
			if (str[i] == '\'' || str[i] == '\"')
				inside_quotes = str[i];
		}
		i++;
	}
	return (i);
}
