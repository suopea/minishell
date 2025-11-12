/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adult_waits.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 11:21:20 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 11:23:33 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	adult_waits_for_the_last_child(void)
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
