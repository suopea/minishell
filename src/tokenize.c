/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 17:42:51 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/21 14:02:17 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

static int is_operator(char c)
{
	return(!!ft_strchr("<>|", c));
}

static size_t	word_length(char *str)
{
	int i;

	i = 0;
	while (str[i] && !is_blank(str[i]) && !is_operator(str[i]))
		i++;
	return (i);
}

static void	word_or_operator(char *str, size_t *i)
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
	{
		add_token(str, i, word_length(str + *i));
	}
}

// assuming the input is already checked for syntax errors
void	tokenize(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !*str)
		return ;
	while (i < ft_strlen(str))	
		word_or_operator(str, &i);
}

