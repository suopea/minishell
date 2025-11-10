/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strings.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 11:06:32 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 12:20:51 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*alloc_append(char *old, char *new, size_t len) // todo error
{
	char	*out;
	size_t	old_len;

	if (!len)
		return (old);
	if (!old)
		old_len = 0;
	else
		old_len = ft_strlen(old);
	out = ft_calloc(old_len + len + 1, 1);
	if (!out)
	{
		d()->error = MALLOC_FAIL;
		return (old);
	}
	if (old)
		ft_strlcpy(out, old, old_len + 1);
	ft_strlcat(out, new, old_len + len + 1);
	if (old)
		free(old);
	return (out);
}

bool	in_alpha_order(char *a, char *b)
{
	while (*a && *b)
	{
		if (*a > *b)
			return (false);
		if (*a < *b)
			return (true);
		a++;
		b++;
	}
	if (*a && !*b)
		return (false);
	if (!*a && !*b && a[-1] == b[-1])
		return (false);
	return (true);
}

bool	is_valid_key(char *key)
{
	if (!key || key[0] == '\0' || (key[0] >= '0' && key[0] <= '9') || *key == '=')
		return (NO);
	while (*key && *key != '=')
	{
		if (!ft_isalnum(*key) && *key != '_')
			return (NO);
		key++;
	}
	return (YES);
}

bool	is_a_number(char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	while (*str)
	{
		if (!ft_isdigit(*str))
			return (NO);
		str++;
	}
	return (YES);
}

int	has_unquoted_spaces(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		maybe_toggle_quote(*str, &quote);
		if (!quote && is_blank(*str))
			return (1);
		str++;
	}
	return (0);
}
