/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_shorteners.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 11:05:34 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:32:21 by ssuopea          ###   ########.fr       */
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

int	free_return(char *to_free, int code)
{
	free(to_free);
	return (code);
}
