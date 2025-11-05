/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_lonely.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:28:00 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/17 10:29:21 by ssuopea          ###   ########.fr       */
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
	char	*command_path;

	command_path = figure_out_path(d()->tokens->argv[0], d()->env_array);
	if (!command_path)
	{
		d()->last_exit = 127;
		perror(d()->tokens->argv[0]);
		free_all_and_exit();
	}
	execve(command_path, d()->tokens->argv, d()->env_array);
}

static void	wait_for_the_lonely_child(pid_t pid)
{
	int	status;

	while (waitpid(pid, &status, 0) == -1)
		continue ;
	if (WIFEXITED(status))
		d()->last_exit = WEXITSTATUS(status);
}
