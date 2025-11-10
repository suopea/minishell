/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:14:36 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:30:42 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	two_pipes(char *str);
static int	start_end_with_pipe(char *str);
static int	only_operators(char *str);
static int	is_empty(char *str);

bool	syntax_fail_1(char *str)
{
	return (is_empty(str) || only_operators(str)
		|| start_end_with_pipe(str) || two_pipes(str));
}

static int	two_pipes(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		maybe_toggle_quote(*str, &quote);
		if (!quote && *str == '|' && (*(str + 1) == '|' || *(str + 2) == '|'))
			return (syntax_error(SYNTAX_TWO_PIPES));
		str++;
	}
	return (0);
}

static int	start_end_with_pipe(char *str)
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

static int	only_operators(char *str)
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

static int	is_empty(char *str)
{
	while (*str == ' ' || *str == '\t')
		str++;
	if (!*str)
		return (syntax_error(SYNTAX_EMPTY));
	return (0);
}
