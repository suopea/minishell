/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:38:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/14 21:27:24 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_pipes(void)
{
	if (d()->cmd_index > 0)
		safer_close(&d()->old_butt);
	safer_close(&d()->pipe[BUTT]);
	safer_close(&d()->pipe[MOUTH]);
}

void	close_pipes_and_exit(void)
{
	close_pipes();
	exit(1);
}

void	free_all_and_exit(void)
{
	rl_clear_history();
	free(d()->readline_line);
	remove_heredoc_files(d()->tokens);
	clear_array_of_strings(d()->env_array);
	clear_all_tokens();
	clear_env_list(d()->env_list);
	safer_close(&d()->stored_streams[0]);
	safer_close(&d()->stored_streams[1]);
	close_pipes();
	exit(d()->last_exit);
}

void	remove_heredoc_files(t_token *token)
{
	while (token)
	{
		if (token->type == HEREDOC && token->argv[0])
		{
			if (!access(token->argv[0], F_OK) && unlink(token->argv[0]) == -1)
				perror("unlink heredoc file failed");

		}
		token = token->next;
	}
}
