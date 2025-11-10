/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:54:38 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:50:25 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char		*maybe_expand_token(char *word);
static void		delete_empty_tokens(void);

/*
- have a position variable and a lookahead variable
- loop
	- move the lookahead until you find an unquoted dollar or the end
	- if it's a dollar sign
		- copy the range between position and lookahead
		- add lookahead to position, zero lookahead
		- copy the value of the variable and move position to after the
			variable name
	- if it's the end
		- copy the range between position and lookahead
*/

int	expand_all(void) // todo error
{
	t_token	*token;

	token = d()->tokens;
	while (token && no_problem())
	{
		if (token->type != PIPE && token->type != HEREDOC)
			token->argv[0] = maybe_expand_token(token->argv[0]);
		token = token->next;
	}
	delete_empty_tokens();
	check_for_ambiguous_redirects();
	if (problem())
		return (FAIL);
	return (SUCCESS);
}

static void	set_to_zero(size_t *a, size_t *b, char *c, char **d)
{
	*a = 0;
	*b = 0;
	*c = 0;
	*d = 0;
}

char	*heredoc_expand(char *word)
{
	size_t	pos;
	size_t	ahead;
	char	quoted;
	char	*out;

	set_to_zero(&pos, &ahead, &quoted, &out);
	(void)quoted;
	while (word[pos + ahead] && no_problem())
	{
		if (is_legit_key(word + pos + ahead))
		{
			out = alloc_append(out, word + pos, ahead);
			pos += ahead;
			ahead = 0;
			out = extract_variable_and_append(word, out, &pos);
		}
		else
			ahead++;
	}
	if (no_problem())
		out = alloc_append(out, word + pos, ahead);
	return (out);
}

static char	*maybe_expand_token(char *word) // todo error
{
	size_t	pos;
	size_t	ahead;
	char	quoted;
	char	*out;

	set_to_zero(&pos, &ahead, &quoted, &out);
	while (word[pos + ahead] && no_problem())
	{
		maybe_toggle_quote(word[pos + ahead], &quoted);
		if (quoted != '\'' && is_legit_key(word + pos + ahead))
		{
			out = alloc_append(out, word + pos, ahead);
			pos += ahead;
			ahead = 0;
			out = extract_variable_and_append(word, out, &pos);
		}
		else
			ahead++;
	}
	if (no_problem())
		out = alloc_append(out, word + pos, ahead);
	free(word);
	return (out);
}

static void	delete_empty_tokens(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token)
	{
		if (!token->argv[0]
			&& (token->type == COMMAND || token->type == NO_TYPE))
		{
			delete_token(token);
			token = d()->tokens;
		}
		else
			token = token->next;
	}
}
