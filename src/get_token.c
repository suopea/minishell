/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_token.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:19:25 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:53:29 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_data	*d(void)
{
	static t_data	data;

	return (&data);
}

/*

ls | one | two
0    1     2

ls | >file | two
0    1(null)   2

*/

t_token	*cmd_at_index(int cmd_to_find)
{
	int		i;
	t_token	*token;

	i = 0;
	token = d()->tokens;
	while (token && i <= cmd_to_find)
	{
		if (token->type == COMMAND)
		{
			if (i == cmd_to_find)
				return (token);
		}
		if (token->type == PIPE)
			i++;
		token = token->next;
	}
	return (NULL);
}

/* get and return the last token of the linked list in t_data */

t_token	*get_last_token(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token && token->next)
		token = token->next;
	return (token);
}

t_token	*first_token_of_segment_at(int index_to_find)
{
	int		pipe_count;
	t_token	*token;

	token = d()->tokens;
	if (index_to_find == 0)
		return (token);
	pipe_count = 0;
	while (token && token->next && pipe_count < index_to_find)
	{
		token = token->next;
		if (token->type == PIPE)
			pipe_count++;
	}
	if (token->next)
		return (token->next);
	return (NULL);
}

t_env_node	*find_variable(char *find_me)
{
	t_env_node	*node;
	size_t		key_len;

	node = d()->env_list;
	key_len = key_length(find_me);
	while (node)
	{
		if (!ft_strncmp(node->key, find_me, key_len))
			return (node);
		node = node->next;
	}
	return (FAIL);
}
