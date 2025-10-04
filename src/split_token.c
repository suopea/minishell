/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_token.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:30:44 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 17:18:58 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*

for each token that's not a pipe or a heredoc
- see if it has unquoted spaces
- if it does, ft_split it
- replace the token with the list created by splitting

*/

static int	has_unquoted_spaces(char *str);
static void	split_token(t_token *token, char *str);
static t_token	*append_word(char *str, t_token *list);
static void	swap_token_with_list(t_token *delete_me, t_token *add_me);

int	split_tokens_with_unquoted_spaces(void) // todo error
{
	t_token	*token;
	t_token	*next;

	token = get_data()->tokens;
	while (token && !get_data()->error)
	{
		next = token->next;
		if (has_unquoted_spaces(token->argv[0]))
			split_token(token, token->argv[0]);
		token = next;
	}
	if (get_data()->error)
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
	t_token	*new_list;

	new_list = NULL;
	while (*str)
	{
		while (is_blank(*str) && *str)
			str++;
		if (!*str)
			break ;
		new_list = append_word(str, new_list);
		if (!new_list)
		{
			get_data()->error = MALLOC_FAIL;
			return ;
		}
		while (!is_blank(*str) && *str)
			str++;
	}
	if (new_list)
		swap_token_with_list(split_me, new_list);
}

static t_token	*append_word(char *str, t_token *list) // todo break down
{
	size_t	len;
	t_token	*new_token;
	t_token	*start;

	len = 0;
	while (!is_blank(str[len]) && str[len])
		len++;
	new_token = create_token(1);
	if (!new_token)
		return (NULL);
	new_token->argv[0] = alloc_append(NULL, str, len);
	if (!new_token->argv[0])
	{
		free(new_token);
		return (NULL);
	}
	if (list)
	{
		start = list;
		while (list->next)
			list = list->next;
		list->next = new_token;
		return (start);
	}
	list = new_token;
	return (list);
}

static t_token	*last_token(t_token *list)
{
	while (list && list->next)	
		list = list->next;
	return (list);
}

static void	swap_token_with_list(t_token *delete_me, t_token *add_me)
{
	t_token	*prev;
	t_token *next;

	if (delete_me == get_data()->tokens)
	{
		delete_token(delete_me);
		last_token(add_me)->next = get_data()->tokens;
		get_data()->tokens = add_me;	
		return ;
	}
	prev = get_data()->tokens;
	next = delete_me->next;
	while (prev->next != delete_me)
		prev = prev->next;
	delete_token(delete_me);
	prev->next = add_me;
	last_token(add_me)->next = next;
}

static int	has_unquoted_spaces(char *str)
{
	char	quote;

	quote = 0;
	while (*str)
	{
		maybe_toggle_quote(*str, &quote);
		if (!quote && is_blank(*str))
			return (1);
		str++;
	}
	return (0);
}
