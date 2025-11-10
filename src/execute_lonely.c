/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_lonely.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:28:00 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/05 12:43:29 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <stdlib.h>

static void	let_the_lonely_child_play(void);
static void	wait_for_the_lonely_child(pid_t pid);

void	execute_lonely_command(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		d()->error = FORK_FAIL;
	}
	else if (pid == 0)
	{
		restore_default_signal_handlers();
		apply_redirections_to_cmd_at(0);
		let_the_lonely_child_play();
	}
	else
	{
		wait_for_the_lonely_child(pid);
	}
}

static void	let_the_lonely_child_play(void)
{
	char	*cmd;
	char	*cmd_path;

	if (!cmd_at_index(0) || problem())
		free_all_and_exit();
	cmd = cmd_at_index(0)->argv[0];
	cmd_path = figure_out_path(cmd_at_index(0)->argv[0], d()->env_array);
	if (!cmd_path)
	{
		print_error_and_set_exit("execute", cmd, "command not found", 127);
		free_all_and_exit();
	}
	if (!strcmp(cmd, cmd_path) && is_directory(cmd))
	{
		print_error_and_set_exit("execute", cmd, "is a directory", 126);
		free(cmd_path);
		free_all_and_exit();
	}
	execve(cmd_path, d()->tokens->argv, d()->env_array);
	perror("execve failed");
	free_all_and_exit();
}

static void	wait_for_the_lonely_child(pid_t pid)
{
	int	status;

	ignore_signals();
	while (waitpid(pid, &status, 0) == -1)
		continue ;
	if (WIFEXITED(status))
		d()->last_exit = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT)
			write(STDERR, "Quit (core dumped)\n", 20);
		else if (WTERMSIG(status) == SIGINT)
			write(STDERR, "\n", 1);
		d()->last_exit = WTERMSIG(status) + 128;
	}
	else
		d()->last_exit = 1;
	init_signal_handlers();
}
