/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:21:42 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/05 13:01:44 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

static void	interrupt_handler(int signal);

static void	heredoc_signal_handler(int signal)
{
	(void)signal;
	close(STDIN);
	d()->heredoc_interrupted = true;
}

void	install_heredoc_signal_handler(void)
{
	signal(SIGINT, heredoc_signal_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	init_signal_handlers(void)
{
	signal(SIGINT, interrupt_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	restore_default_signal_handlers(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

void	ignore_signals(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

static void	interrupt_handler(int signal)
{
	(void)signal;
	ft_putstr_fd("^C\n", STDOUT);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	d()->last_exit = 130;
}
