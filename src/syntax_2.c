/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:23:17 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:31:17 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	unclosed_quote(char *str);
static int	end_redirect(char *str);
static int	operators_row(char *str);

bool	syntax_fail_2(char *str)
{
	return (operators_row(str) || end_redirect(str) || unclosed_quote(str));
}

int	unclosed_quote(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		maybe_toggle_quote(*str, &quote);
		str++;
	}
	if (quote)
		return (syntax_error(SYNTAX_UNCLOSED));
	return (0);
}

int	end_redirect(char *str)
{
	char	*ori;

	ori = str;
	while (*str)
		str++;
	str--;
	while (str > ori && is_blank(*str))
		str--;
	if (*str == '<' || *str == '>')
		return (syntax_error(SYNTAX_END_REDIRECT));
	return (0);
}

int	operators_row(char *str)
{
	int		count;
	char	quote;

	count = 0;
	quote = 0;
	while (*str)
	{
		maybe_toggle_quote(*str, &quote);
		if (*str == '>' || *str == '<')
		{
			count++;
			if (!quote && (count >= 3 || (count >= 2 && is_blank(str[-1]))))
				return (syntax_error(SYNTAX_OPERATORS_ROW));
		}
		if ((*str == '>' && str[1] == '<') || (*str == '<' && str[1] == '>'))
			return (syntax_error(SYNTAX_OPERATORS_ROW));
		else if (*str != '>' && *str != '<' && !is_blank(*str))
			count = 0;
		str++;
	}
	return (0);
}
