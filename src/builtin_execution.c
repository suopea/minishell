/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_execution.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:09:36 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/31 11:26:15 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *command)
{
	return (!ft_strcmp(command, "echo")
			|| !ft_strcmp(command, "pwd")
			|| !ft_strcmp(command, "env")
			|| !ft_strcmp(command, "export")
			|| !ft_strcmp(command, "unset")
			|| !ft_strcmp(command, "exit"));
}

int	execute_lonely_builtin(t_token *token)
{
	int		return_value;
	char	*cmd;

	cmd = token->argv[0];
	return_value = FAIL;
	if (!ft_strcmp(cmd, "echo"))
		return_value = mini_echo(token->argc, token->argv, d()->envp);
	else if (!ft_strcmp(cmd, "pwd"))
		return_value = mini_pwd(token->argc, token->argv, d()->envp);
	else if (!ft_strcmp(cmd, "env"))
		return_value = mini_env(token->argc, token->argv, d()->envp);
	else if (!ft_strcmp(cmd, "export"))
		return_value = mini_export(token->argc, token->argv, d()->envp);
	else if (!ft_strcmp(cmd, "unset"))
		return_value = mini_unset(token->argc, token->argv, d()->envp);
	else if (!ft_strcmp(cmd, "exit"))
		return_value = mini_exit(token->argc, token->argv, d()->envp);
	return (return_value);
}
