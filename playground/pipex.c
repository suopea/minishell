/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/05 11:29:29 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/05 11:40:59 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"

# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>

typedef struct s_pipex
{
	int		pipefd[2];
	int		infile;
	int		outfile;
	pid_t	pid1;
	pid_t	pid2;
	char	*filename;
}			t_pipex;

// pipex.c
void		init_px(t_pipex *px);
void		child(int mode, t_pipex *px, char **av, char **env);
int			open_file(char *filename, int mode, t_pipex *px);
int			parent_wait(t_pipex *px);

// exec.c
void		exec_cmd(char *cmd, char **env);
void		cmd_no(char **cmdarr);
void		error_exit(char *msg, t_pipex *px, int exit_code);

// parse.c
char		*figure_out_path(char *command, char **env);
char		*get_path_from_env(char *usercmd, char **env);
char		*go_through_path_array(char *usercmd, char **dirpath);
char		*try_path(char *dir, char *cmd);
void		free_char_array(char **split);

void	free_char_array(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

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
			free_char_array(path_array);
			return (onepath);
		}
		i++;
	}
	free_char_array(path_array);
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
	if (!command)
		return (NULL);
	if (ft_strchr(command, '/'))
	{
		if (access(command, F_OK) == 0)
			path = ft_strdup(command);
	}
	else
		path = get_path_from_env(command, env);
	return (path);
}

void	error_exit(char *msg, t_pipex *px, int exit_code)
{
	char	*error_msg;

	error_msg = ft_strjoin("pipex: ", msg);
	if (!error_msg)
		perror("pipex: error message malloc failed");
	else
	{
		if (errno)
			perror(error_msg);
		else
			ft_putendl_fd(error_msg, STDERR_FILENO);
		free(error_msg);
	}
	if (px->pipefd[0] != -1)
		close(px->pipefd[0]);
	if (px->pipefd[1] != -1)
		close(px->pipefd[1]);
	if (px->infile != -1)
		close(px->infile);
	if (px->outfile != -1)
		close(px->outfile);
	exit(exit_code);
}

void	cmd_no(char **cmdarr)
{
	ft_putstr_fd("pipex: ", STDERR_FILENO);
	ft_putstr_fd(cmdarr[0], STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_char_array(cmdarr);
	exit(127);
}

void	exec_cmd(char *cmd, char **env)
{
	char	**argv;
	char	*path;

	argv = ft_split(cmd, ' ');
	if (!argv || !argv[0])
		cmd_no(argv);
	path = figure_out_path(argv[0], env);
	if (!path)
		cmd_no(argv);
	execve(path, argv, env);
	if (errno == EACCES)
	{
		perror("execve");
		free_char_array(argv);
		free(path);
		exit(126);
	}
	perror("execve");
	free_char_array(argv);
	free(path);
	exit(1);
}

int	parent_wait(t_pipex *px)
{
	int		status;
	int		exit_status;
	pid_t	pid;

	status = 1;
	exit_status = 1;
	pid = wait(&status);
	while (pid > 0)
	{
		if (pid == px->pid2)
		{
			if (WIFEXITED(status))
				exit_status = (WEXITSTATUS(status));
			else
				exit_status = 1;
		}
		pid = wait(&status);
	}
	return (exit_status);
}

int	open_file(char *filename, int mode, t_pipex *px)
{
	int	fd;

	px->filename = filename;
	if (mode == 0)
	{
		fd = open(filename, O_RDONLY);
		if (fd == -1)
			error_exit(filename, px, 1);
	}
	else
	{
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0664);
		if (fd == -1)
			error_exit(filename, px, 1);
	}
	return (fd);
}

void	child(int mode, t_pipex *px, char **av, char **env)
{
	if (mode == 1)
	{
		px->infile = open_file(av[1], 0, px);
		if (dup2(px->infile, 0) == -1 || dup2(px->pipefd[1], 1) == -1)
			error_exit("Dup2 failed", px, 1);
		close(px->infile);
		close(px->pipefd[0]);
		close(px->pipefd[1]);
		exec_cmd(av[2], env);
	}
	else
	{
		px->outfile = open_file(av[4], 1, px);
		if (dup2(px->pipefd[0], 0) == -1 || dup2(px->outfile, 1) == -1)
			error_exit("Dup2 failed", px, 1);
		close(px->outfile);
		close(px->pipefd[0]);
		close(px->pipefd[1]);
		exec_cmd(av[3], env);
	}
}

void	init_px(t_pipex *px)
{
	px->pipefd[0] = -1;
	px->pipefd[1] = -1;
	px->infile = -1;
	px->outfile = -1;
	px->pid1 = -1;
	px->pid2 = -1;
}

int	main(int ac, char **av, char **env)
{
	t_pipex	px;

	init_px(&px);
	if (ac != 5)
		error_exit("Usage: ./pipex infile cmd1 cmd2 outfile", &px, 2);
	if (pipe(px.pipefd) == -1)
		error_exit("Create Pipe failed", &px, 1);
	px.pid1 = fork();
	if (px.pid1 == -1)
		error_exit("Fork failed", &px, 1);
	if (px.pid1 == 0)
		child(1, &px, av, env);
	px.pid2 = fork();
	if (px.pid2 == -1)
		error_exit("Fork failed", &px, 1);
	if (px.pid2 == 0)
		child(2, &px, av, env);
	close(px.pipefd[0]);
	close(px.pipefd[1]);
	return (parent_wait(&px));
}
