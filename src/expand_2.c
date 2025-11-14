/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 15:40:38 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 11:42:28 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static size_t	name_length(char *str);
static char		*append_exit_code(char *whole);

void	check_for_ambiguous_redirects(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token)
	{
		if (is_a_redirect(token) && token->argv[0]
			&& has_unquoted_spaces(token->argv[0]))
		{
			clear_just_the_strings(token->argv);
			d()->error = AMBIGUOUS;
		}
		token = token->next;
	}
}

bool	is_legit_key(char *str)
{
	return (str[0] == '$' && str[1] && !ft_strchr("\'\" $", str[1]));
}

char	*extract_variable_and_append(char *key, char *whole, size_t *pos)
{
	char	*name;

	if (problem())
		return (whole);
	key += *pos + 1;
	name = NULL;
	name = alloc_append(name, key, name_length(key));
	if (problem())
		return (whole);
	if (mini_getenv(name))
		whole = ft_strjoin(whole, mini_getenv(name));
	else if (!ft_strcmp(name, "?"))
		whole = append_exit_code(whole);
	free(name);
	if (problem())
		return (whole);
	*pos += 1 + name_length(key);
	return (whole);
}

static char		*append_exit_code(char *whole)
{
	char	*exit_string;

	exit_string = ft_itoa(d()->last_exit);
	whole = alloc_append(whole, exit_string, ft_strlen(exit_string));
	free(exit_string);
	return (whole);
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
