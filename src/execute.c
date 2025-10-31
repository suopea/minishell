/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:57:16 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/31 11:26:37 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_pipes(t_token *token);

int	execute(void)
{
	int	pipes_to_create;

	pipes_to_create = count_pipes(d()->tokens);
	if (pipes_to_create == 0)
		if (is_builtin(cmd_at_index(0)->argv[0]))
			execute_lonely_builtin(cmd_at_index(0));
		else
			execute_lonely_command();
	else
	{
		d()->old_butt = -1;
		make_kids_and_let_them_play(pipes_to_create);
	}
	if (d()->error)
		return (FAIL);
	return (SUCCESS);
}

static int	count_pipes(t_token *token)
{
	size_t	count;

	count = 0;
	while (token)
	{
		if (token->type == PIPE)
			count++;
		token = token->next;
	}
	return (count);
}
