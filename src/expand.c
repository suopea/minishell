/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 15:54:38 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/24 16:53:50 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char		*alloc_append(char *old, char *new, size_t len);
static size_t	name_length(char *str);
static char		*extract_variable_and_append(char *in, char *out, size_t *pos);
static int		toggle_single_quote(char c, int *quoted);
static char		*expand_token(char *word);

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

void	expand_all()
{
	t_token	*token;

	token = get_data()->tokens;
	while (token)
	{
		if (token->type != PIPE && token->type != HEREDOC)
		{
			token->argv[0] = expand_token(token->argv[0]);
		}
		token = token->next;
	}
}

static char	*expand_token(char *word)
{
	size_t	position;
	size_t	lookahead;
	int		quoted;
	char	*out;

	position = 0;
	lookahead = 0;
	quoted = 0;
	out = 0;

	while (word[position + lookahead])
	{
		if (word[position + lookahead] == '\'')
			toggle_single_quote(word[position + lookahead], &quoted);
		if (!quoted && word[position + lookahead] == '$')
		{
			out = alloc_append(out, word + position, lookahead);
			position += lookahead;
			lookahead = 0;
			out = extract_variable_and_append(word, out, &position);
		}
		else
			lookahead++;
	}
	out = alloc_append(out, word + position, lookahead);
	return (out);
}

static char	*alloc_append(char *old, char *new, size_t len)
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
	if (old)
		ft_strlcpy(out, old, old_len + 1);
	ft_strlcat(out, new, old_len + len + 1);
	if (old)
		free(old);
	return (out);
}

static char	*extract_variable_and_append(char *in, char *out, size_t *position)
{
	char	*name;

	in += *position + 1;
	name = NULL;
	name = alloc_append(name, in, name_length(in));
	out = alloc_append(out, getenv(name), ft_strlen(getenv(name)));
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

static int	toggle_single_quote(char c, int *quoted)
{
	if (c == '\'')
	{
		if (!*quoted)
			*quoted = 1;
		else
			*quoted = 0;
		return (1);
	}
	return (0);
}
