/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 10:46:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 14:58:35 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int		copy_variable_to_node(t_env_node *token, char *pair);
static size_t	env_variable_count(void);

int	create_env_linked_list(char **envp)
{
	t_env_node	*node;

	if (!*envp)
		return (SUCCESS);
	d()->env_list = ft_calloc(1, sizeof(t_env_node));
	node = d()->env_list;
	while (*envp)
	{
		copy_variable_to_node(node, *envp);
		if (envp[1])
		{
			node->next = ft_calloc(1, sizeof(t_env_node));
			node = node->next;
		}
		envp++;
	}
	return (SUCCESS);
}

t_env_node	*create_variable(char *pair)
{
	t_env_node	*node;

	node = d()->env_list;
	if (node)
	{
		while (node->next)
			node = node->next;
		node->next = ft_calloc(1, sizeof(t_env_node));
		node = node->next;
	}
	else
	{
		node = ft_calloc(1, sizeof(t_env_node));
		d()->env_list = node;	
	}
	node->key = alloc_append(NULL, pair, key_length(pair));
	return (node);
}

int	rebuild_env_array_from_linked_list(t_env_node *node, char **array)
{
	size_t	env_count;
	char	**start;
	size_t	var_length;

	env_count = env_variable_count();
	if (array)
		clear_array_of_strings(array);
	array = ft_calloc(env_count + 1, sizeof(char *));
	start = array;
	while (node)
	{
		var_length = ft_strlen(node->key) + 1 + ft_strlen(node->value);
		*array = ft_calloc(var_length + 1, 1);
		ft_strlcpy(*array, node->key, ft_strlen(node->key) + 1);
		ft_strlcat(*array, "=", ft_strlen(node->key) + 2);
		ft_strlcat(*array, node->value, var_length + 1);
		array++;
		node = node->next;
	}
	*array = NULL;
	d()->env_array = start;
	return (SUCCESS);
}

void	try_to_find_and_delete_env_node(char *key)
{
	t_env_node	*node;

	node = d()->env_list;
	while (node)
	{
		if (!strcmp(key, node->key))
		{
			delete_env_node(node);
			rebuild_env_array_from_linked_list(d()->env_list, d()->env_array);
			return ;
		}
		node = node->next;
	}
}

void	delete_env_node(t_env_node *delete_me)
{
	t_env_node	*node;
	t_env_node	*temp;
	t_env_node	*prev;
	t_data		*data;

	node = d()->env_list;
	data = d();
	if (node && node == delete_me)
	{
		temp = node;
		data->env_list = node->next;
		node = NULL;
	}
	while (node)
	{
		if (node == delete_me)
		{
			temp = node;
			prev->next = node->next;
			break ;
		}
		prev = node;
		node = node->next;
	}
	free(temp->key);
	free(temp->value);
	free_and_null(temp);
}

static size_t	env_variable_count(void)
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

/*
	1234 1234567  length
	USER=ssuopea
	0123456789012  index
*/

static int	copy_variable_to_node(t_env_node *node, char *pair)
{
	int	key_len;

	key_len = key_length(pair);
	node->key = NULL;
	node->value = NULL;
	node->key = alloc_append(NULL, pair, key_len);
	if (pair[key_len + 1])
		node->value = ft_strdup(value_of(pair));
	if (!node->key || (value_of(pair) && !node->value))
	{
		d()->error = MALLOC_FAIL;
		return (FAIL);
	}
	return (SUCCESS);
}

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

char	*mini_getenv(char *key)
{
	t_env_node	*node;

	if (!key)
		return (NULL);
	node = d()->env_list;
	while (node)
	{
		if (!ft_strcmp(key, node->key))
			return (node->value);
		node = node->next;
	}
	return (FAIL);
}
