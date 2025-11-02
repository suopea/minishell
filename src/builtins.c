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
static t_env_node	*node_z(void);

int	is_all_n(char *str)
{
	int	i;

	i = 1;
	if (str[0] != '-')
		return (0);
	while (str[i])
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}


int	mini_echo(int argc, char **argv, char **envp)
{
	int	i;

	(void)argc;
	(void)envp;
	
	if (!argv[1])
    {
        ft_printf("\n");
        return (SUCCESS);
    }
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
	if (!is_all_n(argv[1]))
        ft_printf("\n");
	return (SUCCESS);
}

/*

while (it's a nnnn thing(*argv))
	go to next word


int is a nnnn	thing(char *word)

if the first char is -
and all the other ones are n
then YES
but if there's something else than n
then NO

*/

int	mini_cd(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)envp;
	chdir(argv[1]);
	// printf("I am cd\n");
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
		print_a_la_export();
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

/*

1 find smallest
2 keep finding the smallest that is larger than the previous smallest
3 until you don't find a bigger smallest anymore

*/

static void	print_a_la_export(void)
{
	char		*low_current;
	char		*low_previous;
	char		empty[1] = "";
	t_env_node	*look;

	low_current = d()->env->key;
	low_previous = empty;
	while (true)
	{
		look = d()->env;
		low_current = node_z()->key;
		while (look)
		{
			if (in_alpha_order(look->key, low_current) && in_alpha_order(low_previous, look->key))
				low_current = look->key;
			look = look->next;
		}
		if (low_current == low_previous)
			break ;
		ft_printf("declare -x %s=%s\n", low_current, mini_getenv(low_current));
		low_previous = low_current;
	}
}

static t_env_node	*node_z(void)
{
	t_env_node	*node;
	t_env_node	*biggest;

	node = d()->env;
	biggest = d()->env;
	while (node)
	{
		if (in_alpha_order(biggest->key, node->key))
			biggest = node;
		node = node->next;
	}
	return (biggest);
}

int	mini_pwd(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)envp;
	// printf("I am pwd\n");
	ft_printf("%s\n",getcwd(argv[1], 100));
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
