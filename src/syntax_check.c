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

int	syntax_error(char *str)
{
	ft_printf("syntax error: %s\n\n", str);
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

int	only_operators(char *str)
{
	(void)str;
	return (0);
}


int	syntax_is_correct(char *str)
{
	if (is_empty(str)
		|| only_operators(str))
		return (0);
	return (1);
}

