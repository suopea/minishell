/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_execution.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 11:09:36 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/31 12:13:45 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	choose_and_run_builtin(t_token *token);
static int	reset_std_streams(int fd_in, int fd_out);

int	execute_builtin(t_token *token)
{
	d()->stored_streams[STDIN] = dup(STDIN);
	d()->stored_streams[STDOUT] = dup(STDOUT);
	apply_redirections_to_cmd_at(d()->cmd_index);
	choose_and_run_builtin(token);
	reset_std_streams(d()->stored_streams[STDIN], d()->stored_streams[STDOUT]);
	return (SUCCESS);
}

static int	choose_and_run_builtin(t_token *token)
{
	char	*cmd;

	cmd = token->argv[0];
	if (!ft_strcmp(cmd, "echo"))
		return (mini_echo(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "cd"))
		return (mini_cd(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "pwd"))
		return (mini_pwd(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "env"))
		return (mini_env(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "export"))
		return (mini_export(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "unset"))
		return (mini_unset(token->argc, token->argv, d()->env_array));
	else if (!ft_strcmp(cmd, "exit"))
		mini_exit(token->argc, token->argv, d()->env_array);
	return (FAIL);
}

int	is_builtin(char *command)
{
	return (!ft_strcmp(command, "echo")
			|| !ft_strcmp(command, "cd")
			|| !ft_strcmp(command, "pwd")
			|| !ft_strcmp(command, "env")
			|| !ft_strcmp(command, "export")
			|| !ft_strcmp(command, "unset")
			|| !ft_strcmp(command, "exit"));
}

static int	reset_std_streams(int fd_in, int fd_out)
{
	if (dup2(fd_in, STDIN) == -1)
		return (FAIL);
	if (dup2(fd_out, STDOUT) == -1)
		return (FAIL);
	close(fd_in);
	close(fd_out);
	return (SUCCESS);
}
