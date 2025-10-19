/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 11:38:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/17 11:40:46 by ssuopea          ###   ########.fr       */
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

void	close_and_exit(void)
{
	close_pipes();
	exit (1);

}
