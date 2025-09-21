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

void	add_token(char *str, size_t *i, size_t len)
{
	t_token	*token;

	token = append_token(1);
	token->argv[0] = malloc(len + 1);
	ft_strlcpy(token->argv[0], str + *i, len + 1);
	*i += len;
}
