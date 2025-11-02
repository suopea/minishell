/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 10:55:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/01 16:10:34 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_a_la_export(void);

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
	while (*envp)
	{
		ft_printf("%s\n", *envp);
		envp++;
	}
	return (SUCCESS);
}

int	mini_export(int argc, char **argv, char **envp)
{
	(void)envp;
	t_env_node *node;

	if (argc == 1)
	{
		ft_printf("not yet\n");
		return (SUCCESS);
	}
	argv++;
	while (*argv)
	{
		node = find_variable(*argv);
		if (node && value_of(*argv))
			free_and_null(node->value);
		else
			node = create_variable(*argv);
		if (value_of(*argv))
			node->value = strdup(value_of(*argv));
		argv++;
	}
	rebuild_env_array_from_linked_list(d()->env, d()->envp);
	return (SUCCESS);
}

static void	print_a_la_export(void)
{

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
	argv++;
	while (*argv)
	{
		try_to_find_and_delete_env_node(*argv);
		argv++;
	}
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

