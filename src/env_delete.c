/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_delete.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 16:06:47 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 16:47:39 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env_node	*delete_not_first(t_env_node *node, t_env_node *delete_me);

void	try_to_find_and_delete_env_node(char *key)
{
	t_env_node	*node;

	node = d()->env_list;
	while (node)
	{
		if (!ft_strcmp(key, node->key))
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
	t_data		*data;

	node = d()->env_list;
	data = d();
	if (node && node == delete_me)
	{
		temp = node;
		data->env_list = node->next;
		node = NULL;
	}
	else
		temp = delete_not_first(node, delete_me);
	if (temp)
	{
		free(temp->key);
		free(temp->value);
		free_and_null(temp);
	}
}

t_env_node	*delete_not_first(t_env_node *node, t_env_node *delete_me)
{
	t_env_node	*prev;
	t_env_node	*temp;

	temp = NULL;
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
	return (temp);
}
