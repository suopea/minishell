/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_echo.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:26:15 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:33:10 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int			is_all_n(char *str);

int	mini_echo(char **argv)
{
	int	i;

	i = 1;
	while (argv[i] && is_all_n(argv[i]))
		i++;
	while (argv[i])
	{
		if (argv[i + 1] == NULL)
			ft_printf("%s", argv[i]);
		else
			ft_printf("%s ", argv[i]);
		i++;
	}
	if (argv[1] && !is_all_n(argv[1]))
		ft_printf("\n");
	if (!argv[1])
		ft_printf("\n");
	d()->last_exit = 0;
	return (SUCCESS);
}

static int	is_all_n(char *str)
{
	int	i;

	i = 1;
	if (str[0] != '-' || !str[1])
		return (0);
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}
