/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 10:57:52 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/03 11:30:34 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_argument_to_command(t_token *arg, t_token *cmd);
static void	copy_argv(char **old, char **new);

void	combine_command_with_args(t_token *token)
{
	t_token	*command;
	t_token *delete_me;

	while (token)
	{
		if (token->type == COMMAND)
		{
			command = token;
			while (token && token->type != PIPE)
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
		token = token->next;
	}
}

static void	add_argument_to_command(t_token *arg, t_token *cmd)
{
	// create new argv with one more spot than old one
	char **new_argv;
	
	new_argv = NULL;
	new_argv = ft_calloc(cmd->argc + 1, sizeof(char *));
	copy_argv(cmd->argv, new_argv);


	// copy the old one to the new one
	// copy the command in the end of the new one
	// free the old argv
	// assign the new argv
	// delete cmd token


}

static void	copy_argv(char **old, char **new)
{

}
