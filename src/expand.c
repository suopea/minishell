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

/*

if the variable is inside quotes, it might become
	multiple tokens after expansion (let the quote removal worry about that)

- figure out how many characters until the first $ (that is not in single quotes)
- copy the those characters to the output string
- make a string that contains only the name of the variable
- give that string to getenv and append the output to the output string



*/

static char	*alloc_append(char *old, char *new, size_t len);

static size_t	name_length(char *str)
{
	int	len;

	len = 0;
	str++;
	while (str[len] != '$' && str[len] != ' '  && str[len] != '\"' && str[len])
		len++;
	return (len);
}

char	*extract_variable_and_append(char *input, char *output, size_t *look)
{
	char	*name;

	name = NULL;
	output = NULL;
	name = alloc_append(name, input + 1, name_length(input));
	output = alloc_append(output, getenv(name), ft_strlen(getenv(name)));
	*look += name_length(input);
	return (output);

}

int	toggle_single_quote(char c, char *quote)
{
	if (c == '\'')
	{
		if (!*quote)
			*quote = c;
		else
			*quote = 0;
		return (1);
	}
	return (0);
}

static char	*alloc_append(char *old, char *new, size_t len)
{
	char	*output;
	size_t	old_len;

	if (!len)
		return (NULL);
	if (!old)
		old_len = 0;
	else
		old_len = ft_strlen(old);
	output = ft_calloc(old_len + len + 1, 1);
	if (old)
		ft_strlcpy(output, old, old_len + 1);
	ft_strlcat(output, new, len + 1);
	if (old)
		free(old);
	return (output);
}

static char	*expand_token(char *word)
{
	char	quote;
	char	*output;
	size_t	look;

	look = 0;
	quote = 0;
	output = 0;
	while (word[look])
	{
		toggle_single_quote(word[look], &quote);
		if (!quote && word[look] == '$')
		{
			output = alloc_append(output, word, look);
			word += look;
			output = extract_variable_and_append(word, output, &look);
			word += look;
		}
		else
			look++;
	}
	if (output)
	{
		free(word);
		return (output);	
	}
	return (word);
}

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
