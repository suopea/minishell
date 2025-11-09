/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:24:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 14:59:47 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parsing(char *input);

int	main(int argc, char **argv, char **envp)
{
	char	*input;

	(void) argc;
	(void) argv;
	rl_catch_signals = 0;
	ft_bzero(d(), sizeof(t_data));
	create_env_linked_list(envp);
	rebuild_env_array_from_linked_list(d()->env_list, d()->env_array);
	while (1)
	{
		init_signal_handlers();
		d()->error = 0;
		input = readline("> ");
		d()->readline_line = input;
		if (!input)
			free_all_and_exit();
		add_history(input);
		if (parsing(input) && d()->tokens)
			execute();
		remove_heredoc_files(d()->tokens);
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
		&& check_redirect_to_pipe()
		&& classify_pipes_and_redirects(d()->tokens)
		&& expand_all()
		&& split_tokens_with_unquoted_spaces()
		&& classify_commands_and_args(d()->tokens)
		&& remove_quotes_from_all_tokens(d()->tokens)
		&& combine_command_with_args(d()->tokens)
		&& heredoc(d()->tokens)
	)
	{
		print_tokens(d()->tokens, 1);
		return (SUCCESS);
	}
	else
		return (FAIL);
}
