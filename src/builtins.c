/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 10:55:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 11:59:48 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <readline/readline.h>

static int			is_all_n(char *str);
static void			print_a_la_export(void);
static t_env_node	*node_z(void);
static bool			reasonable_number(char *input);

int	mini_echo(int argc, char **argv, char **envp)
{
	int	i;

	(void)argc;
	(void)envp;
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

int	mini_cd(int argc, char **argv, char **envp)
{
	char	*home_dir;

	(void)envp;
	d()->last_exit = 1;
	if (argc > 2)
	{
		ft_printf("cd: too many arguments\n");
		return (FAIL);
	}
	if (!argv[1])
	{
		home_dir = mini_getenv("HOME");
		if (!home_dir || !home_dir[0])
		{
			ft_printf("cd: HOME not set\n");
			return (FAIL);
		}
		chdir(home_dir);
	}
	else
		chdir(argv[1]);
	d()->last_exit = 0;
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
	d()->last_exit = 0;
	return (SUCCESS);
}

int	mini_export(int argc, char **argv, char **envp)
{
	t_env_node	*node;

	(void)envp;
	d()->last_exit = 0;
	if (argc == 1)
	{
		print_a_la_export();
		return (SUCCESS);
	}
	argv++;
	while (*argv)
	{
		if (is_valid_key(*argv))
		{
			node = find_variable(*argv);
			if (node && value_of(*argv))
				free_and_null(node->value);
			else
				node = create_variable(*argv);
			if (value_of(*argv))
				node->value = ft_strdup(value_of(*argv));
		}
		else
			print_error_and_set_exit("export: \'", *argv, "\' not a valid identifier", 1);	
		argv++;
	}
	rebuild_env_array_from_linked_list(d()->env_list, d()->env_array);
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

	low_current = d()->env_list->key;
	low_previous = empty;
	while (true)
	{
		look = d()->env_list;
		low_current = node_z()->key;
		while (look)
		{
			if (in_alpha_order(look->key, low_current)
				&& in_alpha_order(low_previous, look->key))
				low_current = look->key;
			look = look->next;
		}
		if (low_current == low_previous)
			break ;
		if (!mini_getenv(low_current))
			ft_printf("declare -x %s=\"\"\n", low_current);
		else
			ft_printf("declare -x %s=\"%s\"\n", low_current, mini_getenv(low_current));
		low_previous = low_current;
	}
}

static t_env_node	*node_z(void)
{
	t_env_node	*node;
	t_env_node	*biggest;

	node = d()->env_list;
	biggest = d()->env_list;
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
	char	*pwd;

	(void)argc;
	(void)argv;
	(void)envp;
	pwd = getcwd(NULL, 0);
	if (pwd)
		ft_printf("%s\n", pwd);
	else
	{
		pwd = mini_getenv(argv[1]);
		if (pwd)
			ft_printf("%s\n", pwd);
	}
	if (pwd)
		d()->last_exit = 0;
	else
		d()->last_exit = 1;
	free(pwd);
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
	d()->last_exit = 0;
	return (SUCCESS);
}

void	mini_exit(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	(void)envp;
	if (argc == 2)
	{
		// todo check for numeric argument
		if (reasonable_number(argv[1]))
			d()->last_exit = ft_atoi(argv[1]);
		else
		{
			perror("not a reasonable number");
			return ;
		}
	}
	if (argc > 2)
	{
		perror("too many arguments");
		d()->last_exit = 1;
		return ;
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
