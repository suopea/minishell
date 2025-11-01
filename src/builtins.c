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
