/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:54:38 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 14:35:27 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	name_length(char *str);
static char		*extract_variable_and_append(char *in, char *out, size_t *pos);
static char			*maybe_expand_token(char *word);

/*

- have a position variable and a lookahead variable
- loop
	- move the lookahead until you find an unquoted dollar or the end
	- if it's a dollar sign
		- copy the range between position and lookahead
		- add lookahead to position, zero lookahead
		- copy the value of the variable and move position to after the variable name
	- if it's the end
		- copy the range between position and lookahead

*/

int	expand_all() // todo error
{
	t_token	*token;

	token = get_data()->tokens;
	while (token && !get_data()->error)
	{
		if (token->type != PIPE && token->type != HEREDOC)
			token->argv[0] = maybe_expand_token(token->argv[0]);
		token = token->next;
	}
	if (get_data()->error)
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
	(void) quoted;
	while (word[pos + ahead] && !get_data()->error)
	{
		if (word[pos + ahead] == '$')
		{
			out = alloc_append(out, word + pos, ahead);
			pos += ahead;
			ahead = 0;
			out = extract_variable_and_append(word, out, &pos);
		}
		else
			ahead++;
	}
	if (!get_data()->error)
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
	while (word[pos + ahead] && !get_data()->error)
	{
		maybe_toggle_quote(word[pos + ahead], &quoted);
		if (quoted != '\'' && word[pos + ahead] == '$')
		{
			out = alloc_append(out, word + pos, ahead);
			pos += ahead;
			ahead = 0;
			out = extract_variable_and_append(word, out, &pos);
		}
		else
			ahead++;
	}
	if (!get_data()->error)
		out = alloc_append(out, word + pos, ahead);
	return (out);
}

char	*alloc_append(char *old, char *new, size_t len) // todo error
{
	char	*out;
	size_t	old_len;

	if (!len)
		return (old);
	if (!old)
		old_len = 0;
	else
		old_len = ft_strlen(old);
	out = ft_calloc(old_len + len + 1, 1);
	if (!out)
	{
		get_data()->error = MALLOC_FAIL;
		return (old);
	}
	if (old)
		ft_strlcpy(out, old, old_len + 1);
	ft_strlcat(out, new, old_len + len + 1);
	if (old)
		free(old);
	return (out);
}

static char	*extract_variable_and_append(char *in, char *out, size_t *position) // todo error
{
	char	*name;

	if (get_data()->error)
		return (out);
	in += *position + 1;
	name = NULL;
	name = alloc_append(name, in, name_length(in));
	if (get_data()->error)
		return (out);
	out = alloc_append(out, getenv(name), ft_strlen(getenv(name)));
	if (get_data()->error)
		return (out);
	*position += 1 + name_length(in);
	return (out);
}

static size_t	name_length(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '$' && str[len] != ' '
		&& str[len] != '\"' && str[len] != '\''
		&& str[len])
		len++;
	return (len);
}
