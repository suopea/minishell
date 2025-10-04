/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_token.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 13:57:04 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/21 13:58:34 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

void	append_token_and_add_text(char *str, size_t *i, size_t len) // todo error
{
	t_token	*token;

	token = append_token(1);
	if (get_data()->error)
		return ;
	token->argv[0] = malloc(len + 1);
	if (!token->argv[0])
	{
		get_data()->error = MALLOC_FAIL;
		return ;
	}
	ft_strlcpy(token->argv[0], str + *i, len + 1);
	*i += len;
}
