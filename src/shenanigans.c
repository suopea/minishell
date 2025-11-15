/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shenanigans.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 20:18:51 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/14 21:08:09 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

static bool	has_double_dot(char **argv);
static bool	path_is_sus(char *str);
static bool	paths_are_safe_to_rm(char **argv);

bool	detect_shenanigans(void)
{
	int	i;

	i = 0;
	while (cmd_at_index(i))
	{
		if (!ft_strcmp(cmd_at_index(i)->argv[0], "mkdir")
			&& !ft_strcmp(cmd_at_index(i)->argv[1], "-p"))
			ft_putendl_fd("I have a bad feeling about this...", STDOUT);
		else if (!ft_strcmp(cmd_at_index(i)->argv[0], "rm")
			&& (has_double_dot(cmd_at_index(i)->argv)
				|| !paths_are_safe_to_rm(cmd_at_index(i)->argv)))
		{
			ft_putendl_fd("\nI'm sorry Dave. \n\
I'm afraid I can't do that.\n", STDOUT);
			return (FAIL);
		}
		i++;
	}
	return (SUCCESS);
}

static bool	paths_are_safe_to_rm(char **argv)
{
	argv++;
	while (*argv)
	{
		if (path_is_sus(*argv))
			return (NO);
		argv++;
	}
	return (YES);
}

static bool	path_is_sus(char *str)
{
	int		i;
	char	*cwd;

	i = 0;
	cwd = getcwd(NULL, 0);
	if (!cwd)
		free_all_and_exit();
	while (cwd[i] && str[i] && cwd[i] == str[i])
		i++;
	if (!str[i] && (!cwd[i] || cwd[i] == '/' || (i > 0 && cwd[i - 1] == '/')))
	{
		free(cwd);
		return (YES);
	}
	free(cwd);
	return (NO);
}

static bool	has_double_dot(char **argv)
{
	int	i;

	while (*argv)
	{
		i = 0;
		while (argv[i])
		{
			if (argv[i][0] == '.' && argv[i][1] == '.')
				return (YES);
			i++;
		}
		argv++;
	}
	return (NO);
}
