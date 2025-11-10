/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_helpers.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 16:09:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 16:11:34 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	key_length(char *pair)
{
	int	len;

	len = 0;
	while (pair[len] && pair[len] != '=')
		len++;
	return (len);
}

char	*value_of(char *pair)
{
	if (pair[key_length(pair)])
		return (pair + key_length(pair) + 1);
	return (NULL);
}

size_t	env_variable_count(void)
{
	t_env_node	*token;
	size_t		count;

	token = d()->env_list;
	count = 0;
	while (token)
	{
		token = token->next;
		count++;
	}
	return (count);
}
