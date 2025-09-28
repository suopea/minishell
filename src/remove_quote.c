/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quote.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/28 16:55:44 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/28 17:22:59 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	remove_quotes(char *str);
void	remove_char(char *c);

void	remove_quotes_from_all_tokens(t_token *token)
{
	while (token)
	{
		if (token->type != PIPE && token->type != HEREDOC)
		{
			remove_quotes(token->argv[0]);
		}
		token = token->next;
	}
}

void	remove_quotes(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		if (!quote && (*str == '\"' || *str == '\''))
		{
			maybe_toggle_quote(*str, &quote);
			remove_char(str);
		}
		else if (quote && *str == quote)
		{
			maybe_toggle_quote(*str, &quote);
			remove_char(str);
		}
		else
			str++;
	}
}

void	remove_char(char *c)
{
	while (c[1])
	{
		c[0] = c[1];
		c++;
	}
	c[0] = 0;
}
