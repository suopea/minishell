/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:30:39 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:31:09 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool			reasonable_number(char *input);

void	mini_exit(int argc, char **argv)
{
	if (argc > 2)
	{
		prexit("too many arguments", NULL, NULL, 2);
		if (is_a_number(argv[1]))
		{
			d()->last_exit = 1;
			return ;
		}
	}
	if (argc == 2)
	{
		if (!is_a_number(argv[1]))
			prexit("exit", argv[1], "not a number", 2);
		else if (reasonable_number(argv[1]))
			d()->last_exit = ft_atoi(argv[1]);
		else
			prexit("exit", argv[1], "not a reasonable number", 1);
	}
	free_all_and_exit();
}

static bool	reasonable_number(char *input)
{
	size_t	digits;

	digits = 0;
	if (*input == '-' || *input == '+')
		input++;
	while (*input == '0')
		input++;
	while (ft_isdigit(*input))
	{
		input++;
		digits++;
	}
	return (*input == 0 && digits < 8);
}
