/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   classify.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 12:17:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/24 13:14:40 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
find < << >> > operators and classify the next one accordingly
remove the < << >> > token
find pipes and classify them
*/

static void	classify_redirect(t_token *token)
{
	char *word;

	word = token->argv[0];
	if (word[0] == '<')
	{
		if (word[1])
			token->next->type = HEREDOC;
		else
			token->next->type = INFILE;
	}
	else
	{
		if (word[1])			
			token->next->type = APPEND;
		else
			token->next->type = OUTFILE;
	}
}

void	classify_pipes_and_redirects(void)
{
	t_token *token;
	t_token *delete_me;

	token = get_data()->tokens;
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
}
