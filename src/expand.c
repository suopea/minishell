/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:54:38 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 14:20:48 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	name_length(char *str);
static char		*extract_variable_and_append(char *in, char *out, size_t *pos);
static char		*maybe_expand_token(char *word);
static void		delete_empty_tokens(void);
static bool		is_legit_key(char *str);
static void		check_for_ambiguous_redirects(void);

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

static void	check_for_ambiguous_redirects(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token)
	{
		if (is_a_redirect(token) && token->argv[0]
			&& has_unquoted_spaces(token->argv[0]))
		{
			clear_just_the_strings(token->argv);
		}
		token = token->next;
	}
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

static bool	is_legit_key(char *str)
{
	return (str[0] == '$' && str[1] && str[1] != '$'
			&& str[1] != '\'' && str[1] != '\"' && str[1] != ' ');
}

static char	*extract_variable_and_append(char *key, char *whole_str,
											size_t *position) // todo error
{
	char	*name;

	if (problem())
		return (whole_str);
	key += *position + 1;
	name = NULL;
	name = alloc_append(name, key, name_length(key));
	if (problem())
		return (whole_str);
	if (mini_getenv(name))
		whole_str = alloc_append(whole_str, mini_getenv(name),
				ft_strlen(mini_getenv(name)));
	else if (!ft_strcmp(name, "?"))
		whole_str = alloc_append(whole_str, ft_itoa(d()->last_exit),
				ft_strlen(ft_itoa(d()->last_exit)));
	free(name);
	if (problem())
		return (whole_str);
	*position += 1 + name_length(key);
	return (whole_str);
}

static size_t	name_length(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '$' && str[len] != ' ' && str[len] != '\"'
		&& str[len] != '\'' && str[len])
		len++;
	return (len);
}
