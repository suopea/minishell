/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:57:16 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:51:21 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <sys/stat.h>

static bool	no_permission(t_token *token);
static int	count_pipes(t_token *token);

int	execute(void)
{
	int	pipes_to_create;

	if (no_permission(d()->tokens))
		return (FAIL);
	d()->cmd_index = 0;
	pipes_to_create = count_pipes(d()->tokens);
	if (pipes_to_create == 0)
	{
		if (cmd_at_index(0) && is_builtin(cmd_at_index(0)->argv[0]))
			execute_builtin(cmd_at_index(0));
		else
			execute_lonely_command();
	}
	else
	{
		d()->old_butt = -1;
		make_kids_and_let_them_play(pipes_to_create);
	}
	if (problem())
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

static bool	no_permission(t_token *token)
{
	while (token)
	{
		if (token->argv && token->argv[0]
			&& (token->type == OUTFILE || token->type == APPEND)
			&& (access(token->argv[0], W_OK) && !access(token->argv[0], F_OK)))
			return (!prexit("redirect", token->argv[0],
					"would like to keep things the way they are", 1));
		if (token->argv && token->argv[0] && token->type == INFILE)
		{
			if (access(token->argv[0], R_OK) && !access(token->argv[0], F_OK))
				return (!prexit("redirect", token->argv[0],
						"prefers to keep their secrets", 1));
			if (is_a_redirect(token) && access(token->argv[0], F_OK))
				return (!prexit("redirect", token->argv[0],
						"seems to be missing", 1));
		}
		token = token->next;
	}
	return (false);
}

int	is_directory(char *name)
{
	struct stat	stat_buffer;

	if (!access(name, F_OK) && stat(name, &stat_buffer))
	{
		perror("stat failed");
		return (-1);
	}
	return (S_ISDIR(stat_buffer.st_mode));
}
