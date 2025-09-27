/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 17:42:51 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 14:42:43 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void		go_through_the_input(char *str, size_t *i);
static size_t	word_length(char *str);
static int		is_blank(char c);
static int		is_operator(char c);

void	tokenize(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !*str)
		return ;
	while (i < ft_strlen(str))	
		go_through_the_input(str, &i);
}

static void	go_through_the_input(char *str, size_t *i)
{
	while (is_blank(str[*i]))
		*i += 1;
	if (!str[*i])
		return;
	if (is_operator(str[*i]))
	{
		if (str[*i + 1] == str[*i])
			add_token(str, i, 2);
		else
			add_token(str, i, 1);
	}
	else
		add_token(str, i, word_length(str + *i));
}

static size_t	word_length(char *str)
{
	int i;
	char inside_quotes;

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

static int	is_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

static int is_operator(char c)
{
	return(!!ft_strchr("<>|", c));
}
