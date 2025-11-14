/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 13:39:10 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:05:39 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* you give the function an array of strings (like argv) and you should
 * free the strings
 * AND then free the array */

void	clear_array_of_strings(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		array[i] = NULL;
		i++;
	}
	free(array);
	array = NULL;
}

void	clear_just_the_strings(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		array[i] = NULL;
		i++;
	}
}

/*
- remove and free all tokens
- free also all the strings in the argv of each token 
	(using clear_array_of_strings)
*/

void	clear_all_tokens(void)
{
	t_token	*token;
	t_token	*temp;

	token = d()->tokens;
	while (token)
	{
		temp = token;
		clear_array_of_strings(temp->argv);
		token = token->next;
		free_and_null(temp);
	}
	d()->tokens = NULL;
}

t_token	*clear_these_tokens(t_token *token)
{
	t_token	*temp;

	while (token)
	{
		temp = token;
		clear_array_of_strings(temp->argv);
		token = token->next;
		free_and_null(temp);
	}
	return (NULL);
}

void	clear_env_list(t_env_node *node)
{
	t_env_node	*delete_me;

	while (node)
	{
		delete_me = node;
		node = node->next;
		delete_env_node(delete_me);
	}
}
