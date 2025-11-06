/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:22:32 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/21 15:26:56 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	syntax_error(char *str);
int			is_space(char c);
void		toggle_quote(char c, char *quote);
int			unclosed_quote(char *str);
int			end_redirect(char *str);
int			operators_row(char *str);
int			two_pipes(char *str);
int			start_end_with_pipe(char *str);
int			only_operators(char *str);
int			is_empty(char *str);

int	syntax_is_correct(char *str)
{
	if (is_empty(str) || only_operators(str) || start_end_with_pipe(str)
		|| two_pipes(str)
		|| operators_row(str)
		|| end_redirect(str) || unclosed_quote(str))
		return (FAIL);
	return (SUCCESS);
}

static int	syntax_error(char *str)
{
	ft_putstr_fd("syntax error: ", STDERR);
	ft_putstr_fd(str, STDERR);
	ft_putstr_fd("\n", STDERR);
	d()->last_exit = 2;
	return (1);
}

int	check_redirect_to_pipe(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token)
	{
		if (is_operator(token->argv[0][0]) && token->next->argv[0][0] == '|')
			return (syntax_error(SYNTAX_REDIRECT_TO_PIPE));
		token = token->next;
	}
	return (SUCCESS);
}

int	is_space(char c)
{
	if (c == ' ' || c == '\t')
		return (1);
	return (0);
}

// 'j"' "'s"
// c = ', quote = 0  --> quote = '
// c = j, quote = '  --> quote stays same
// c = ", quote = '  --> quote stays same
// c = ', quote = '  --> quote = 0
// c =  , quote = 0  --> quote stays same
// c = ", quote is 0 --> quote = "
// c = ', quote is " --> quote stays same
// c = s, quote is ", stays same
// c = ", quote is ", change to zero

void	toggle_quote(char c, char *quote)
{
	if ((c == '\'' || c == '\"') && *quote == 0)
		*quote = c;
	else if (c == *quote)
		*quote = 0;
}

int	unclosed_quote(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		toggle_quote(*str, &quote);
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
	while (str > ori && is_space(*str))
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
		toggle_quote(*str, &quote);
		if (*str == '>' || *str == '<')
		{
			count++;
			if (!quote && (count >= 3 || (count >= 2 && is_space(str[-1]))))
				return (syntax_error(SYNTAX_OPERATORS_ROW));
		}
		if ((*str == '>' && str[1] == '<') || (*str == '<' && str[1] == '>'))
			return (syntax_error(SYNTAX_OPERATORS_ROW));
		else if (*str != '>' && *str != '<' && !is_space(*str))
			count = 0;
		str++;
	}
	return (0);
}

int	two_pipes(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		toggle_quote(*str, &quote);
		if (!quote && *str == '|' && (*(str + 1) == '|' || *(str + 2) == '|'))
			return (syntax_error(SYNTAX_TWO_PIPES));
		str++;
	}
	return (0);
}

int	start_end_with_pipe(char *str)
{
	int	len;

	while (*str == ' ')
		str++;
	len = ft_strlen(str);
	if (str[0] == '|')
		return (syntax_error(SYNTAX_START_PIPE));
	while (len > 0 && str[len - 1] == ' ')
		str--;
	if (str[len - 1] == '|')
		return (syntax_error(SYNTAX_END_PIPE));
	return (0);
}

int	only_operators(char *str)
{
	while (*str == ' ')
		str++;
	while (*str == '<' || (*str == '<' && *str + 1 == '<') || *str == '>'
		|| (*str == '>' && *str + 1 == '>'))
		str++;
	while (*str == ' ')
		str++;
	if (!*str)
		return (syntax_error(SYNTAX_ONLY_OPERATORS));
	return (0);
}

int	is_empty(char *str)
{
	while (*str == ' ' || *str == '\t')
		str++;
	if (!*str)
		return (syntax_error(SYNTAX_EMPTY));
	return (0);
}

