/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   classify.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:17:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/24 16:09:08 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
find < << >> > operators and classify the next one accordingly
remove the < << >> > token
find pipes and classify them
*/

static void	classify_redirect(t_token *token);

int	classify_pipes_and_redirects(t_token *token)
{
	t_token *delete_me;

	while (token)
	{
		if (token->argv[0][0] == '<' || token->argv[0][0] == '>')
		{
			delete_me = token;
			token = token->next;
			classify_redirect(delete_me);
			delete_token(delete_me);
		}
		else
		{
			if (token->argv[0][0] == '|')
				token->type = PIPE;
			token = token->next;
		}
	}
	return (SUCCESS);
}

int	classify_commands_and_args(t_token *token)
{
	while (token)
	{
		if (token->type == NO_TYPE)
		{
			token->type = COMMAND;
			token = token->next;
			while (token && token->type != PIPE)
			{
				if (token->type == NO_TYPE)
					token->type = ARGUMENT;
				token = token->next;
			}
		}
		else
			token = token->next;
	}
	return (SUCCESS);
}

static void	classify_redirect(t_token *token)
{
	char *word;

	word = token->argv[0];
	if (word[0] == '<')
	{
		if (word[1] == '<')
			token->next->type = HEREDOC;
		else
			token->next->type = INFILE;
	}
	else
	{
		if (word[1] == '>')			
			token->next->type = APPEND;
		else
			token->next->type = OUTFILE;
	}
}
