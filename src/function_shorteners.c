/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_shorteners.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 11:05:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 11:06:23 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*free_and_return_null(t_token *free_me)
{
	free(free_me);
	return (NULL);
}
