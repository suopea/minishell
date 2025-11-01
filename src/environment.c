/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 10:46:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/01 14:14:40 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	key_length(char *pair);
static int	duplicate_key_value_pair(t_env_node *token, char *pair);
static size_t env_variable_count(void);
static size_t	variable_length(t_env_node *node);

int	create_env_linked_list(char **envp)
{
	t_env_node	*token;

	d()->env = ft_calloc(1, sizeof(t_env_node));
	token = d()->env;
	while (*envp)
	{
		duplicate_key_value_pair(token, *envp);
		if (envp[1])
		{
			token->next = ft_calloc(1, sizeof(t_env_node));
			token = token->next;
		}
		envp++;	
	}
	return (SUCCESS);
}

int	rebuild_env_array_from_linked_list(t_env_node *env_node, char **env_array)
{
	size_t	env_count;
	char	**start;

	env_count = env_variable_count();
	if (env_array)
		clear_array_of_strings(env_array);
	env_array = ft_calloc(env_count, sizeof(char *));
	start = env_array;
	while (env_node)
	{
		*env_array = ft_calloc(variable_length(env_node), 1);
		ft_strlcpy(*env_array, env_node->key, ft_strlen(env_node->key) + 1);
		ft_strlcat(*env_array, "=", ft_strlen(env_node->key) + 2);
		ft_strlcat(*env_array, env_node->value, variable_length(env_node) + 1);
		env_array++;
		env_node = env_node->next;
	}
	*env_array = NULL;
	d()->envp = start;
	return (SUCCESS);	
}

static size_t	variable_length(t_env_node *node)
{
	return (ft_strlen(node->key) + 1 + ft_strlen(node->value));
}

static size_t env_variable_count(void)
{
	t_env_node	*token;
	size_t		count;

	token = d()->env;
	count = 0;
	while (token)
	{
		token = token->next;
		count++;	
	}
	return (count);
}

/*
	1234 1234567  length
	USER=ssuopea
	0123456789012  index
*/

static int	duplicate_key_value_pair(t_env_node *token, char *pair)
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
