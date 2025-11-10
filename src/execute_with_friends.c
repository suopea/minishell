/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_with_friends.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:29:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 14:33:31 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

static void	child_does_child_things(int pipe_count);
static int	pipe_up_the_kid(int max_index);
static void	run_the_child_at_index(int index);
static void	make_pipe_and_make_the_old_pipe_old(void);
static void	adult_waits_for_the_last_child(void);

void	make_kids_and_let_them_play(int pipe_count)
{
	pid_t	pid;

	d()->cmd_index = 0;
	if (pipe(d()->pipe) == -1)
	{
		d()->error = PIPE_FAIL;
		return ;
	}
	while (d()->cmd_index <= pipe_count && no_problem())
	{
		pid = fork();
		if (pid == 0)
			child_does_child_things(pipe_count);
		make_pipe_and_make_the_old_pipe_old();
		d()->last_process = pid;
		d()->cmd_index++;
	}
	close_pipes();
	ignore_signals();
	adult_waits_for_the_last_child();
}

static void	adult_waits_for_the_last_child(void)
{
	int		status;
	pid_t	fresh_corpse;

	fresh_corpse = 0;
	while (errno != ECHILD)
	{
		fresh_corpse = waitpid(-1, &status, 0);
		if (fresh_corpse == -1 && errno != EINTR)
			return ;
		if (fresh_corpse == d()->last_process)
		{
			if (WIFEXITED(status))
				d()->last_exit = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
			{
				if (WTERMSIG(status) == SIGQUIT)
					ft_putstr_fd("Quit (core dumped)\n", STDERR);
				if (WTERMSIG(status) == SIGINT)
					ft_putstr_fd("\n", STDERR);
				d()->last_exit = 128 + WTERMSIG(status);
			}
			else
				d()->last_exit = 1;
		}
	}
}

static void	child_does_child_things(int pipe_count)
{
	restore_default_signal_handlers();
	if (pipe_up_the_kid(pipe_count) == FAIL)
	{
		close_pipes();
		exit (d()->error);
	}
	if (apply_redirections_to_cmd_at(d()->cmd_index) == FAIL)
	{
		close_pipes();
		exit (d()->error);
	}
	run_the_child_at_index(d()->cmd_index);
}

static int	pipe_up_the_kid(int pipe_count)
{
	if (d()->cmd_index < pipe_count)
	{
		if (dup2(d()->pipe[MOUTH], STDOUT) == -1)
		{
			d()->error = DUP_FAIL;
			return (FAIL);
		}
	}
	if (d()->cmd_index > 0)
	{
		if (dup2(d()->old_butt, STDIN) == -1)
		{
			d()->error = DUP_FAIL;
			return (FAIL);
		}
	}
	close_pipes();
	return (SUCCESS);
}

static void	run_the_child_at_index(int index)
{
	t_token	*cmd;
	char	*cmd_path;

	cmd = cmd_at_index(index);
	if (!cmd)
		close_and_exit();
	if (is_builtin(cmd->argv[0]))
	{
		execute_builtin(cmd);
		exit (d()->last_exit);
	}
	cmd_path = figure_out_path(cmd->argv[0], d()->env_array);
	if (!cmd_path)
	{
		print_error_and_set_exit("execute", cmd->argv[0], "command not found", 127);
		free_all_and_exit();
	}
	if (!strcmp(cmd->argv[0], cmd_path) && is_directory(cmd->argv[0]))
	{
		print_error_and_set_exit("execute", cmd->argv[0], "is a directory", 126);
		free(cmd_path);
		free_all_and_exit();
	}
	execve(cmd_path, cmd->argv, d()->env_array);
	perror("execve failed");
	free_all_and_exit();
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
