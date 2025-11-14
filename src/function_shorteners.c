/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_shorteners.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 11:05:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:12:47 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	free_token_and_return_yes(t_token *free_me)
{
	free(free_me);
	return (YES);
}

bool	free_string_and_return_yes(char *free_me)
{
	free(free_me);
	return (YES);
}
