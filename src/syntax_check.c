/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:22:32 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/20 18:25:23 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

# define SYNTAX_EMPTY "say something"
# define SYNTAX_ONLY_OPERATORS "I have no words"
# define SYNTAX_START_PIPE "can't start with a pipe"
# define SYNTAX_END_PIPE "can't end with a pipe"
# define SYNTAX_OPERATORS_ROW "two operatooooooors dun dun duu didi du twoooooooo ... operators in a row"
# define SYNTAX_REDIRECT_TO_PIPE "can't redirect to a pipe"
# define SYNTAX_END_REDIRECT "bash has the patience to wait for your redirect, minishell doesn't"
# define SYNTAX_UNCLOSED "don't leave me hanging"

int	syntax_error(char *str)
{
	ft_printf("syntax terror: %s\n\n", str);
	return (1);
}

int	is_empty(char *str)
{
	while (*str == ' ')
		str++;
	if (!*str)
		return (syntax_error(SYNTAX_EMPTY));
	return (0);
}

int	syntax_is_correct(char *str)
{
	if (is_empty(str))
		return (0);
	return (1);
}

