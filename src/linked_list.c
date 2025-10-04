/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 14:33:19 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/15 15:52:47 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_data	*get_data(void)
{
	static t_data	data;

	return (&data);
}

/*	
allocate a new token (new node)
we don't put it into a linked list, only create a token/node
we don't give any strings to it yet
allocate argv (but not the strings themselves, only the array of strings)
create_token will be used by append_token and insert_token
*/

t_token *create_token(int argc)  // todo error
{
	t_token *new_token;
	new_token = malloc(sizeof(t_token));
	if (!new_token)
		return (NULL);
	new_token->type = NO_TYPE;
	new_token->argc = argc;
	new_token->argv = calloc(1, sizeof(char*) * (argc + 1));
	if (!new_token->argv)
	{
		free (new_token);
		return (NULL);
	}
	new_token->next = NULL;
	return (new_token);
}

/* get and return the last token of the linked list in t_data */

t_token	*get_last_token(void)
{
	t_token *token = get_data()->tokens;
	while(token && token->next)
		token = token->next;
	return token;
}

/* create a token and put it in the end of the linked list */

t_token	*append_token(int argc) // todo error
{
	t_token *new_token;
	new_token = create_token(argc);
	if (!new_token)
	{
		get_data()->error = MALLOC_FAIL;
		return (NULL);
	}
	t_token *last = get_last_token();
	if(!last)
	{
		get_data()->tokens = new_token;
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
 *		- not the only one, but the first one (you need to change the pointer in t_data) */

void assert(bool condition)
{
	if (!condition)
		ft_printf("Something bad happened!\n");
}

void	delete_token(t_token *delete_me)
{
	t_token *the_tokens = get_data()->tokens;
	t_token *temp;
	t_token *prev;
	t_data *data = get_data();

	if (the_tokens && the_tokens == delete_me)
	{
		temp = the_tokens;
		data->tokens = the_tokens->next;
		the_tokens = NULL;
	}
	while(the_tokens)
	{
		if(the_tokens == delete_me)
		{
			temp = the_tokens;
			prev->next = the_tokens->next;
			break ;
		}
		prev = the_tokens;
		the_tokens = the_tokens->next;
	}
	assert(temp == delete_me);
	clear_array_of_strings(temp->argv);
	free_and_null(temp);
}

/* create and insert a token in the middle of the list, next to the one given as input*/

t_token	*insert_token(t_token *next_to_me, int argc) // todo error
{
	t_token *new_token;

	new_token = create_token(argc);
	if (!new_token)
	{
		get_data()->error = MALLOC_FAIL;
		return (NULL);
	}
	new_token->next = next_to_me->next;
	next_to_me->next = new_token;
	return (new_token);
}

void	free_and_null(void *ptr)
{
	free(ptr);
	ptr = NULL;
}

/* you give the function an array of strings (like argv) and you should 
 * free the strings
 * AND then free the array */

void	clear_array_of_strings(char **array)
{
	int i = 0;
	while(array[i])
	{
		free(array[i]);
		array[i] = NULL;
		i++;
	}
	free(array);
	array = NULL;
}

/* - remove and free all tokens
 * - free also all the strings in the argv of each token (using clear_array_of_strings) */

void	clear_all_tokens(void)
{
	t_token *tokenlist = get_data()->tokens;
	t_token *temp;

	while(tokenlist)
	{
		temp = tokenlist;
		clear_array_of_strings(temp->argv);
		tokenlist = tokenlist->next;
		free_and_null(temp);
	}
	t_data *data = get_data();
	data->tokens = NULL;
}
