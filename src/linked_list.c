/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 14:33:19 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 11:51:20 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*delete_not_first(t_token *node, t_token *delete_me);

/*
allocate a new token (new node)
we don't put it into a linked list, only create a token/node
we don't give any strings to it yet
allocate argv (but not the strings themselves, only the array of strings)
create_token will be used by append_token and insert_token
*/

t_token	*create_token(int argc)
{
	t_token	*new_token;

	new_token = malloc(sizeof(t_token));
	if (!new_token)
	{
		d()->error = MALLOC_FAIL;
		return (NULL);
	}
	new_token->type = NO_TYPE;
	new_token->argc = argc;
	new_token->argv = ft_calloc(1, sizeof(char *) * (argc + 1));
	if (!new_token->argv)
	{
		free(new_token);
		d()->error = MALLOC_FAIL;
		return (NULL);
	}
	new_token->next = NULL;
	return (new_token);
}

/* create a token and put it in the end of the linked list */

t_token	*append_token(int argc)
{
	t_token	*new_token;
	t_token	*last;

	new_token = create_token(argc);
	if (!new_token)
	{
		d()->error = MALLOC_FAIL;
		return (NULL);
	}
	last = get_last_token();
	if (!last)
	{
		d()->tokens = new_token;
		return (new_token);
	}
	new_token->next = NULL;
	last->next = new_token;
	return (new_token);
}

/*	- remove the token from the linked list
 *	- think about what happens if the token to be deleted is
 *		- the only one on the list
 *		- not the only one, but the last one
 *		- not the only one,
			but the first one (you need to change the pointer in t_data) */

void	delete_token(t_token *delete_me)
{
	t_token	*token;
	t_token	*temp;

	token = d()->tokens;
	if (token && token == delete_me)
	{
		temp = token;
		d()->tokens = token->next;
		token = NULL;
	}
	else
		temp = delete_not_first(token, delete_me);
	clear_array_of_strings(temp->argv);
	free_and_null(temp);
}

static t_token	*delete_not_first(t_token *node, t_token *delete_me)
{
	t_token	*prev;
	t_token	*temp;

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

/* create and insert a token in the middle of the list,
	next to the one given as input*/

t_token	*insert_token(t_token *next_to_me, int argc)
{
	t_token	*new_token;

	new_token = create_token(argc);
	if (!new_token)
	{
		d()->error = MALLOC_FAIL;
		return (NULL);
	}
	new_token->next = next_to_me->next;
	next_to_me->next = new_token;
	return (new_token);
}
