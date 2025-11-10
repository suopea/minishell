/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:22:32 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:32:35 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int			is_space(char c);
void		toggle_quote(char c, char *quote);

int	syntax_is_correct(char *str)
{
	if (syntax_fail_1(str) || syntax_fail_2(str))
		return (FAIL);
	return (SUCCESS);
}

int	syntax_error(char *str)
{
	ft_putstr_fd("syntax error: ", STDERR);
	ft_putstr_fd(str, STDERR);
	ft_putstr_fd("\n", STDERR);
	d()->last_exit = 2;
	return (1);
}

int	check_redirect_to_pipe(void)
{
	t_token	*token;

	token = d()->tokens;
	while (token)
	{
		if (is_operator(token->argv[0][0]) && token->next->argv[0][0] == '|')
			return (!syntax_error(SYNTAX_REDIRECT_TO_PIPE));
		token = token->next;
	}
	return (SUCCESS);
}
