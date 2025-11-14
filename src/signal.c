/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 10:21:42 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/10 15:53:01 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

static void	interrupt_handler(int signal);
static void	heredoc_signal_handler(int signal);

void	init_signal_handlers(void)
{
	signal(SIGINT, interrupt_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	install_heredoc_signal_handler(void)
{
	signal(SIGINT, heredoc_signal_handler);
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

static void	heredoc_signal_handler(int signal)
{
	(void)signal;
	close(STDIN);
	d()->heredoc_interrupted = true;
	d()->last_exit = 130;
}
