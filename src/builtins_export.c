/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_export.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:21:42 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:24:39 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void			print_a_la_export(void);
static t_env_node	*node_z(void);
static void			print_one_line_a_la_export(char *key);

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
