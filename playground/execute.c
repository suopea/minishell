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

#include "minishell.h"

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
char		*fit_cmdpath(char **cmdarr, char **env);
char		*findpath_env(char **usercmd, char **env);
char		*checkcmd(char **usercmd, char **dirpath);
char		*try_path(char *dir, char *cmd);
void		free_split(char **split);

void	free_split(char **split)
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
	char	*onepath;

	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	onepath = ft_strjoin(tmp, cmd);
	free(tmp);
	if (!onepath)
		return (NULL);
	if (access(onepath, F_OK) == 0)
		return (onepath);
	free(onepath);
	return (NULL);
}

char	*checkcmd(char **usercmd, char **dirpath)
{
	int		i;
	char	*onepath;

	i = 0;
	onepath = NULL;
	while (dirpath[i])
	{
		onepath = try_path(dirpath[i], usercmd[0]);
		if (onepath)
		{
			free_split(dirpath);
			return (onepath);
		}
		i++;
	}
	free_split(dirpath);
	return (NULL);
}

char	*findpath_env(char **usercmd, char **env)
{
	int		i;
	char	*envpath;
	char	**dirpath;
	char	*onepath;

	i = 0;
	envpath = NULL;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
		{
			envpath = env[i] + 5;
			break ;
		}
		i++;
	}
	if (!envpath)
		return (NULL);
	dirpath = ft_split(envpath, ':');
	if (!dirpath)
		return (NULL);
	onepath = checkcmd(usercmd, dirpath);
	return (onepath);
}

char	*fit_cmdpath(char **cmdarr, char **env)
{
	char	*cmd_path;

	cmd_path = NULL;
	if (!cmdarr || !cmdarr[0])
		return (NULL);
	if (ft_strchr(cmdarr[0], '/'))
	{
		if (access(cmdarr[0], F_OK) == 0)
			cmd_path = ft_strdup(cmdarr[0]);
	}
	else
		cmd_path = findpath_env(cmdarr, env);
	return (cmd_path);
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
	free_split(cmdarr);
	exit(127);
}

void	exec_cmd(char *cmd, char **env)
{
	char	**cmdarr;
	char	*cmd_path;

	cmdarr = ft_split(cmd, ' ');
	if (!cmdarr || !cmdarr[0])
		cmd_no(cmdarr);
	cmd_path = fit_cmdpath(cmdarr, env);
	if (!cmd_path)
		cmd_no(cmdarr);
	execve(cmd_path, cmdarr, env);
	if (errno == EACCES)
	{
		perror("execve");
		free_split(cmdarr);
		free(cmd_path);
		exit(126);
	}
	perror("execve");
	free_split(cmdarr);
	free(cmd_path);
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
