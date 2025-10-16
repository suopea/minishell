/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:24:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/16 12:55:29 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing(char *input);
t_data	*d(void);

int	main(int argc, char **argv, char **envp)
{
	char *input;

	(void) argc;
	get_data()->argv = argv;
	get_data()->envp = envp;
	while (1)
	{
		get_data()->error = 0;
		input = readline("> ");
		if(input)
			add_history(input);
		if (!ft_strcmp(input, "exit"))
		{
			rl_clear_history();
			free(input);
			exit(0);
		}
		if (parsing(input))
		{
			// print_tokens(get_data()->tokens, 1);
			execute();
		}
		if (get_data()->error)
			ft_printf("error");
		// draw the rest of the fucking owl
		clear_all_tokens();
		free(input);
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
	)
		return (SUCCESS);
	else
		return (FAIL);

}
