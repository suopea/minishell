/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:57:16 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/05 17:21:56 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	pipe_count(t_token *token);
static void	execute_lonely_command(void);
static void	let_the_lonely_child_play(void);
static void	wait_for_the_lonely_child(pid_t pid);

int	execute(void)
{
	if (!pipe_count(get_data()->tokens))
	{
		execute_lonely_command();
	}

	if (get_data()->error)
		return (FAIL);
	return (SUCCESS);
}

static void	let_the_lonely_child_play(void)
{
	char	*command_path;

	command_path = figure_out_path(get_data()->tokens->argv[0], get_data()->envp);
	execve(command_path, get_data()->tokens->argv, get_data()->envp);
}

static void	wait_for_the_lonely_child(pid_t pid)
{
	int	status;

	while (waitpid(pid, &status, 0) == -1)
	{}
}

static void	execute_lonely_command(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		get_data()->error = FORK_FAIL;
	}
	else if (pid == 0)
	{
		let_the_lonely_child_play();	
	}
	else
	{
		wait_for_the_lonely_child(pid);
	}
}

static int	pipe_count(t_token *token)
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
