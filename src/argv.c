/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 10:57:52 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:20:27 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_argument_to_command(t_token *arg, t_token *cmd);
static void	copy_argv(char **old, char **new);
static void	create_argv(t_token *token);

int	create_argv_for_every_cmd(void)
{
	int	i;

	i = 0;
	while (cmd_at_index(i) && no_problem())
	{
		create_argv(cmd_at_index(i));
		i++;
	}
	if (problem())
		return (FAIL);
	return (SUCCESS);
}

static void	create_argv(t_token *token)
{
	t_token	*command;
	t_token	*delete_me;

	command = token;
	while (token && token->type != PIPE && no_problem())
	{
		if (token->type == ARGUMENT)
		{
			add_argument_to_command(token, command);
			delete_me = token;
			token = token->next;
			delete_token(delete_me);
		}
		else
			token = token->next;
	}
}

static void	add_argument_to_command(t_token *arg, t_token *cmd)
{
	char	**new_argv;

	new_argv = NULL;
	cmd->argc++;
	new_argv = ft_calloc(cmd->argc + 1, sizeof(char *));
	if (!new_argv)
	{
		d()->error = MALLOC_FAIL;
		return ;
	}
	copy_argv(cmd->argv, new_argv);
	new_argv[cmd->argc - 1] = ft_strdup(arg->argv[0]);
	if (!new_argv[cmd->argc - 1])
	{
		clear_array_of_strings(new_argv);
		d()->error = MALLOC_FAIL;
		return ;
	}
	free(cmd->argv);
	cmd->argv = new_argv;
}

static void	copy_argv(char **old, char **new)
{
	while (*old)
	{
		*new = *old;
		old++;
		new++;
	}
}
