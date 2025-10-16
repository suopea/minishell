/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 15:57:16 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/16 12:58:35 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <unistd.h>

static int	count_pipes(t_token *token);
static void	execute_lonely_command(void);
static void	let_the_lonely_child_play(void);
static void	wait_for_the_lonely_child(pid_t pid);
static void	make_kids_and_let_them_play(int pipes_to_create);
static void	pipe_up_the_kid(int max_index);
static void	init_pipes(void);
void	run_the_child_at_index(void);
void	make_pipe_and_make_the_old_pipe_old(void);


int	execute(void)
{
	int	pipes_to_create;

	pipes_to_create = count_pipes(d()->tokens);
	if (pipes_to_create == 0)
		execute_lonely_command();
	else
	{
		init_pipes();
		make_kids_and_let_them_play(pipes_to_create);
	}
	if (d()->error)
		return (FAIL);
	return (SUCCESS);
}

static void	init_pipes(void)
{
	d()->pipe[BUTT] = -1;
	d()->pipe[MOUTH] = -1;
	d()->old_butt = -1;
}

static void	make_kids_and_let_them_play(int pipes_to_create)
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

	close(d()->old_butt);
	close(d()->pipe[BUTT]);
	close(d()->pipe[MOUTH]);
	while (waitpid(d()->last_process, &status, 0) == -1)
	{}
}

void	run_the_child_at_index(void)
{
	t_token	*cmd;
	char	*cmd_path;

	cmd = cmd_at_index(d()->cmd_index);
	fprintf(stderr, "%i, %s\n", d()->cmd_index, cmd->argv[0]);
	cmd_path = figure_out_path(cmd->argv[0], d()->envp);
	execve(cmd_path, cmd->argv, d()->envp);
}

void	make_pipe_and_make_the_old_pipe_old(void)
{
	if (d()->old_butt != -1)
		close(d()->old_butt);
	d()->old_butt = d()->pipe[BUTT];
	close(d()->pipe[MOUTH]);
	if (pipe(d()->pipe) == -1)
	{
		d()->error = PIPE_FAIL;
		return ;
	}
}

static void	pipe_up_the_kid(int pipe_count)
{
	fprintf(stderr, "child %i\n", d()->cmd_index);
	if (d()->cmd_index == 0)
	{
		if (dup2(d()->pipe[MOUTH], STDOUT) == -1)
		{
			d()->error = DUP_FAIL;
			return ;
		}
		close(d()->pipe[BUTT]);
		close(d()->pipe[MOUTH]);
	}
	else if (d()->cmd_index == pipe_count)
	{
		if (dup2(d()->old_butt, STDIN) == -1)
		{
			d()->error = DUP_FAIL;
			return ;
		}
		close(d()->old_butt);
		close(d()->pipe[BUTT]);
		close(d()->pipe[MOUTH]);
	}
	else
	{
		if (dup2(d()->old_butt, STDIN) == -1
		 || dup2(d()->pipe[MOUTH], STDOUT) == -1)
		{
			d()->error = DUP_FAIL;
			return ;
		}
		close(d()->old_butt);
		close(d()->pipe[BUTT]);
		close(d()->pipe[MOUTH]);
	}
}

t_token	*cmd_at_index(int cmd_to_find)
{
	int		i;
	t_token	*token;

	i = 0;
	token = d()->tokens;
	while (token && i <= cmd_to_find)
	{
		if (token->type == COMMAND)
		{
			if (i == cmd_to_find)
				return (token);
		}
		if (token->type == PIPE)
			i++;
		token = token->next;
	}
	return (NULL);
}












static void	let_the_lonely_child_play(void)
{
	char	*command_path;

	command_path = figure_out_path(d()->tokens->argv[0], d()->envp);
	execve(command_path, d()->tokens->argv, d()->envp);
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
		d()->error = FORK_FAIL;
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
