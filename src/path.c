/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 17:10:53 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/05 17:17:57 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*try_path(char *dir, char *cmd)
{
	char	*tmp;
	char	*path;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	path = ft_strjoin(tmp, cmd);
	free(tmp);
	if (!path)
		return (NULL);
	if (access(path, F_OK) == 0)
		return (path);
	free(path);
	return (NULL);
}

char	*go_through_path_array(char *command, char **path_array)
{
	int		i;
	char	*onepath;

	i = 0;
	onepath = NULL;
	while (path_array[i])
	{
		onepath = try_path(path_array[i], command);
		if (onepath)
		{
			clear_array_of_strings(path_array);
			return (onepath);
		}
		i++;
	}
	clear_array_of_strings(path_array);
	return (NULL);
}

char	*get_path_from_env(char *command, char **env)
{
	int		i;
	char	*path_from_env;
	char	**path_array;
	char	*path_final;

	i = 0;
	path_from_env = NULL;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			path_from_env = env[i] + 5;
			break ;
		}
		i++;
	}
	if (!path_from_env)
		return (NULL);
	path_array = ft_split(path_from_env, ':');
	if (!path_array)
		return (NULL);
	path_final = go_through_path_array(command, path_array);
	return (path_final);
}

char	*figure_out_path(char *command, char **env)
{
	char	*path;

	path = NULL;
	if (!command || !command[0])
		return (NULL);
	if (ft_strchr(command, '/'))
	{
		if (access(command, F_OK) == 0)
			path = ft_strdup(command);
	}
	else
		path = get_path_from_env(command, env);
	if (!path && !access(command, F_OK))
		path = ft_strdup(command);
	return (path);
}
