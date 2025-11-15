/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 10:55:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:49:19 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	update_pwd_to(char *target);

int	mini_cd(int argc, char **argv)
{
	char	*home_dir;
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (argc > 2)
		return (prexit("cd: too many arguments", NULL, NULL, 1));
	if (!argv[1])
	{
		home_dir = mini_getenv("HOME");
		if (!home_dir || !home_dir[0])
		{
			free(cwd);
			return (prexit("cd: HOME not set", NULL, NULL, 1));
		}
		if (update_pwd_to(home_dir) != SUCCESS)
			return (free_return(cwd, FAIL));
	}
	else if (!is_directory(argv[1]))
	{
		free(cwd);
		return (prexit("cd", argv[1], "not a directory", 1));
	}
	else if (update_pwd_to(argv[1]) != SUCCESS)
		return (free_return(cwd, FAIL));
	return (free_return(cwd, SUCCESS));
}

static int	update_pwd_to(char *target)
{
	char	*oldcwd;
	char	*newcwd;

	oldcwd = getcwd(NULL, 0);
	if (chdir(target) == -1)
	{
		free(oldcwd);
		return (prexit("cd", target, strerror(errno), 1));
	}
	newcwd = getcwd(NULL, 0);
	if (!newcwd)
	{
		free(oldcwd);
		return (prexit("cd", "error retrieving current directory: getcwd: \
			cannot access parent directories:", strerror(errno), 1));
	}
	if (oldcwd)
	{
		update_env_variable("OLDPWD", oldcwd);
		free(oldcwd);
	}
	update_env_variable("PWD", newcwd);
	free(newcwd);
	d()->last_exit = 0;
	return (SUCCESS);
}

int	mini_env(char **envp)
{
	while (*envp)
	{
		ft_printf("%s\n", *envp);
		envp++;
	}
	d()->last_exit = 0;
	return (SUCCESS);
}

int	mini_pwd(void)
{
	char	*pwd;

	pwd = getcwd(NULL, 0);
	d()->last_exit = 0;
	if (pwd)
	{
		ft_printf("%s\n", pwd);
		free(pwd);
	}
	else
	{
		pwd = mini_getenv("PWD");
		if (pwd)
			ft_printf("%s\n", pwd);
		else
			d()->last_exit = 1;
	}
	return (SUCCESS);
}

int	mini_unset(char **argv)
{
	(void)argv;
	argv++;
	while (*argv)
	{
		try_to_find_and_delete_env_node(*argv);
		argv++;
	}
	d()->last_exit = 0;
	return (SUCCESS);
}
