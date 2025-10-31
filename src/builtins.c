/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 10:55:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/31 11:28:57 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	mini_echo(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am echo number %i\n", d()->cmd_index);
	return (SUCCESS);
}

int	mini_cd(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am cd\n");
	return (SUCCESS);
}

int	mini_env(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am env\n");
	return (SUCCESS);
}

int	mini_export(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am export\n");
	return (SUCCESS);
}

int	mini_pwd(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am pwd\n");
	return (SUCCESS);
}

int	mini_unset(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am unset\n");
	return (SUCCESS);
}

int	mini_exit(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	printf("I am exit\n");
	return (SUCCESS);
}

