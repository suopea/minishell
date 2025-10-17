/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_with_friends.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:29:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/17 11:29:11 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	pipe_up_the_kid(int max_index);
static void	run_the_child_at_index(void);
static void	make_pipe_and_make_the_old_pipe_old(void);

void	make_kids_and_let_them_play(int pipes_to_create)
{
	int	status;
	int	pid;

	d()->cmd_index = 0;
	if (pipe(d()->pipe) == -1)
	{
		d()->error = PIPE_FAIL;
		return ;
	}
	while (d()->cmd_index <= pipes_to_create && !d()->error)
	{
		pid = fork();
		if (pid == 0)
		{
			pipe_up_the_kid(pipes_to_create);
			run_the_child_at_index();
		}
		make_pipe_and_make_the_old_pipe_old();
		d()->cmd_index++;
	}
	safer_close(&d()->old_butt);
	safer_close(&d()->pipe[BUTT]);
	safer_close(&d()->pipe[MOUTH]);
	while (waitpid(d()->last_process, &status, 0) == -1)
	{}
}

static void	pipe_up_the_kid(int pipe_count)
{
	if (d()->cmd_index < pipe_count)
	{
		if (dup2(d()->pipe[MOUTH], STDOUT) == -1)
		{
			d()->error = DUP_FAIL;
			return ;
		}
	}
	if (d()->cmd_index > 0)
	{
		if (dup2(d()->old_butt, STDIN) == -1)
		{
			d()->error = DUP_FAIL;
			return ;
		}
	}
	if (d()->cmd_index > 0)
		safer_close(&d()->old_butt);
	safer_close(&d()->pipe[BUTT]);
	safer_close(&d()->pipe[MOUTH]);
}

static void	run_the_child_at_index(void)
{
	t_token	*cmd;
	char	*cmd_path;

	cmd = cmd_at_index(d()->cmd_index);
	if (!cmd)
		exit (1);
	cmd_path = figure_out_path(cmd->argv[0], d()->envp);
	execve(cmd_path, cmd->argv, d()->envp);
}

static void	make_pipe_and_make_the_old_pipe_old(void)
{
	if (d()->old_butt != -1)
		safer_close(&d()->old_butt);
	d()->old_butt = d()->pipe[BUTT];
	safer_close(&d()->pipe[MOUTH]);
	if (pipe(d()->pipe) == -1)
	{
		d()->error = PIPE_FAIL;
		return ;
	}
}

