/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 10:46:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/01 13:18:53 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	key_length(char *pair);
static int	duplicate_key_value_pair(t_env_token *token, char *pair);

int	create_env_linked_list(char **envp)
{
	t_env_token	*token;

	d()->env = ft_calloc(1, sizeof(t_env_token));
	token = d()->env;
	while (*envp)
	{
		duplicate_key_value_pair(token, *envp);
		if (envp[1])
		{
			token->next = ft_calloc(1, sizeof(t_env_token));
			token = token->next;
		}
		envp++;	
	}
	return (SUCCESS);
}

/*
	1234 1234567  length
	USER=ssuopea
	0123456789012  index
*/

static int	duplicate_key_value_pair(t_env_token *token, char *pair)
{
	int	key_len;

	key_len = key_length(pair);
	token->key = NULL;
	token->value = NULL;
	token->key = alloc_append(token->key, pair, key_len);
	if (pair[key_len + 1])
		token->value = ft_strdup(pair + key_len + 1);
	if (!token->key || (pair[key_len + 1] && !token->value))
	{
		d()->error = MALLOC_FAIL;
		return (FAIL);
	}
	return (SUCCESS);
}

static int	key_length(char *pair)
{
	int	len;

	len = 0;
	while (pair[len] && pair[len] != '=')
		len++;
	return (len);
}
