/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:38:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 12:46:35 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	close_pipes(void)
{
	if (d()->cmd_index > 0)
		safer_close(&d()->old_butt);
	safer_close(&d()->pipe[BUTT]);
	safer_close(&d()->pipe[MOUTH]);
}

int	no_problem(void)
{
	return (!d()->error);
}

int	problem(void)
{
	return (d()->error);
}

void	close_and_exit(void)
{
	close_pipes();
	exit(1);
}

void	free_all_and_exit(void)
{
	fprintf(stderr, "freeing all\n");
	rl_clear_history();
	free(d()->readline_line);
	remove_heredoc_files(d()->tokens);
	clear_array_of_strings(d()->env_array);
	clear_all_tokens();
	clear_env_list(d()->env_list);
	safer_close(&d()->stored_streams[0]);
	safer_close(&d()->stored_streams[1]);
	close_pipes();
	exit(d()->last_exit);
}
