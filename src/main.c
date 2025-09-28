/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:24:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/27 14:25:15 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "tests.h" // EVAL

int	main(void)
{
	char *input;

	while (1)
	{
		input = readline("> ");
		// if (!syntax_is_correct(input))
		// 	error
		tokenize(input);
		classify_pipes_and_redirects(get_data()->tokens);
		expand_all();
		split_tokens_with_unquoted_spaces();
		classify_commands_and_args(get_data()->tokens);
		// heredoc
		// reorder list
		// execute
		// draw the rest of the fucking owl
		print_tokens(get_data()->tokens, 1);
		clear_all_tokens();
	}
}
