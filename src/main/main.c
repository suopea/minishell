/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:24:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/01 16:08:06 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing(char *input);

int	main(int argc, char **argv, char **envp)
{
	char *input;

	(void) argc;
	// (void) envp;
	d()->argv = argv;
	d()->envp = NULL;
	create_env_linked_list(envp);
	rebuild_env_array_from_linked_list(d()->env, d()->envp);	
	while (1)
	{
		d()->error = 0;
		d()->last_exit = 0;
		input = readline("> ");
		if(input)
			add_history(input);
		if (!ft_strcmp(input, "exit"))
		{
			rl_clear_history();
			free(input);
			exit(0);
		}
		if (parsing(input) && d()->tokens)
		{
			execute();
		}
		// draw the rest of the fucking owl
		clear_all_tokens();
		free(input);
		if (problem())
			perror("error");
	}
}

static int	parsing(char *input)
{
	if (syntax_is_correct(input)
		&& tokenize(input)
		&& classify_pipes_and_redirects(get_data()->tokens)
		&& expand_all()
		&& split_tokens_with_unquoted_spaces()
		&& classify_commands_and_args(get_data()->tokens)
		&& remove_quotes_from_all_tokens(get_data()->tokens)
		&& combine_command_with_args(get_data()->tokens)
		&& heredoc(get_data()->tokens)
	)
		return (SUCCESS);
	else
		return (FAIL);

}
