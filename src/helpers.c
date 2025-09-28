/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:49:20 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 17:19:00 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

int is_operator(char c)
{
	return(!!ft_strchr("<>|", c));
}

int	maybe_toggle_quote(char c, char *quote)
{
	if (c == *quote)
	{
		*quote = 0;
		return (1);
	}
	if (!*quote && (c == '\'' || c == '\"'))
	{
		*quote = c;
		return (1);
	}
	return (0);
}

