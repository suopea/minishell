/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 10:55:13 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/14 20:49:27 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include <readline/readline.h>

static int			is_all_n(char *str);
static void			print_a_la_export(void);
static t_env_node	*node_z(void);
static bool			reasonable_number(char *input);
static void			update_env_variable(char *key, char *value);
int					update_pwd_to(char *target);
static void	print_one_line_a_la_export(char *key);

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

int	free_return(char *to_free, int code)
{
	free(to_free);
	return (code);
}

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
			return (prexit("cd: HOME not set", NULL, NULL, 1));
		if (update_pwd_to(home_dir) != SUCCESS)
			free_return(cwd, FAIL);
	}
	else if (!is_directory(argv[1]))
		return (prexit("cd", argv[1], "not a directory", 1));
	else
	{
		if (update_pwd_to(argv[1]) != SUCCESS)
			free_return(cwd, FAIL);
	}
	return (free_return(cwd, SUCCESS));
}

int	update_pwd_to(char *target)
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

int	mini_export(int argc, char **argv)
{
	d()->last_exit = 0;
	if (argc == 1)
	{
		if (d()->env_list)
			print_a_la_export();
		return (SUCCESS);
	}
	argv++;
	while (*argv)
	{
		if (is_valid_key(*argv))
			update_env_variable(*argv, value_of(*argv));
		else
			prexit("export", *argv, "not a valid identifier", 1);
		argv++;
	}
	return (SUCCESS);
}

static void	update_env_variable(char *key, char *value)
{
	t_env_node	*node;

	node = find_variable(key);
	if (node && value)
		free_and_null(node->value);
	else
		node = create_variable(key);
	if (value)
		node->value = ft_strdup(value);
	rebuild_env_array_from_linked_list(d()->env_list, d()->env_array);
}

/*

1 find smallest
2 keep finding the smallest that is larger than the previous smallest
3 until you don't find a bigger smallest anymore

*/

static void	print_a_la_export(void)
{
	char		*lowest;
	char		*low_previous;
	char		empty[1];
	t_env_node	*look;

	empty[0] = 0;
	lowest = d()->env_list->key;
	low_previous = empty;
	while (true)
	{
		look = d()->env_list;
		lowest = node_z()->key;
		while (look)
		{
			if (in_alpha_order(look->key, lowest)
				&& in_alpha_order(low_previous, look->key))
				lowest = look->key;
			look = look->next;
		}
		if (lowest == low_previous)
			break ;
		print_one_line_a_la_export(lowest);
		low_previous = lowest;
	}
}

static void	print_one_line_a_la_export(char *key)
{
	if (!mini_getenv(key))
		ft_printf("declare -x %s=\"\"\n", key);
	else
		ft_printf("declare -x %s=\"%s\"\n", key, mini_getenv(key));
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
