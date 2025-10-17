/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   safer_alternatives.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:33:15 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/17 11:12:09 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_and_null(void *ptr)
{
	if (ptr)
		free(ptr);
	ptr = NULL;
}

void	safer_close(int	*fd)
{
	if (*fd == -1)
		return ;
	close(*fd);
	*fd = -1;
}
