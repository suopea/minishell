/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:30:44 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:13:10 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*

for each token that's not a pipe or a heredoc
- see if it has unquoted spaces
- if it does, ft_split it
- replace the token with the list created by splitting

*/

static void		split_token(t_token *token, char *str);
static t_token	*append_word(char *str, t_token *list);
static void		swap_token_with_list(t_token *delete_me, t_token *add_me);

int	split_tokens_with_unquoted_spaces(void)
{
	t_token	*token;
	t_token	*next;

	token = d()->tokens;
	while (token && no_problem())
	{
		next = token->next;
		if (token->argv && token->argv[0] && token->type == NO_TYPE
			&& has_unquoted_spaces(token->argv[0]))
			split_token(token, token->argv[0]);
		token = next;
	}
	if (problem())
		return (FAIL);
	return (SUCCESS);
}

/*

- create temporary list with the words from the string
- find the previous token of split_me
- previous_token->next = temp_list
- last of the temp list ->next = split_me->next
- remove split_me

*/

static void	split_token(t_token *split_me, char *str)
{
	t_token	*temp;

	temp = NULL;
	while (*str)
	{
		while (is_blank(*str) && *str)
			str++;
		if (!*str)
			break ;
		temp = append_word(str, temp);
		if (!temp)
		{
			d()->error = MALLOC_FAIL;
			return ;
		}
		while (!is_blank(*str) && *str)
			str++;
	}
	if (temp)
		swap_token_with_list(split_me, temp);
}

static t_token	*append_word(char *str, t_token *temp)
{
	size_t	len;
	t_token	*new_token;
	t_token	*start;

	len = 0;
	while (!is_blank(str[len]) && str[len])
		len++;
	new_token = create_token(1);
	if (!new_token)
		return (clear_these_tokens(temp));
	new_token->argv[0] = alloc_append(NULL, str, len);
	if (!new_token->argv[0] && free_token_and_return_yes(new_token))
		return (clear_these_tokens(temp));
	if (temp)
	{
		start = temp;
		while (temp->next)
			temp = temp->next;
		temp->next = new_token;
		return (start);
	}
	temp = new_token;
	return (temp);
}

static t_token	*last_token(t_token *token)
{
	while (token && token->next)
		token = token->next;
	return (token);
}

static void	swap_token_with_list(t_token *delete_me, t_token *add_me)
{
	t_token	*prev;
	t_token	*next;

	if (delete_me == d()->tokens)
	{
		delete_token(delete_me);
		last_token(add_me)->next = d()->tokens;
		d()->tokens = add_me;
		return ;
	}
	prev = d()->tokens;
	next = delete_me->next;
	while (prev->next != delete_me)
		prev = prev->next;
	delete_token(delete_me);
	prev->next = add_me;
	last_token(add_me)->next = next;
}
