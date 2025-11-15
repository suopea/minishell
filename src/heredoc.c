/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:54:29 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/12 12:27:21 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <stdio.h>

static int	do_heredoc_thing(t_token *token);
static char	*gene_heredoc_file_name(void);
static int	write_in_file(char *delimiter, int fd, int quoted);
static int	replace_old_stdin(int old_stdin);

int	heredoc(t_token *token)
{
	int	old_stdin;

	install_heredoc_signal_handler();
	d()->heredoc_interrupted = false;
	old_stdin = dup(STDIN);
	if (old_stdin < 0)
		return (FAIL);
	while (token && !d()->heredoc_interrupted && no_problem())
	{
		if (token->type == HEREDOC && token->argv[0])
			do_heredoc_thing(token);
		token = token->next;
	}
	replace_old_stdin(old_stdin);
	if (d()->error == DUP_FAIL)
		free_all_and_exit();
	if (d()->heredoc_interrupted)
	{
		return (FAIL);
	}
	if (no_problem())
		return (SUCCESS);
	return (FAIL);
}

static int	do_heredoc_thing(t_token *token)
{
	int		fd;
	char	*file_name;
	int		quoted;

	quoted = NO;
	if (ft_strchr(token->argv[0], '\'') || ft_strchr(token->argv[0], '\"'))
		quoted = YES;
	remove_quotes(token->argv[0]);
	file_name = gene_heredoc_file_name();
	if (!file_name)
		return (FAIL);
	fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
		return (free_string_and_return_yes(file_name));
	while (write_in_file(token->argv[0], fd, quoted) && no_problem())
		continue ;
	close(fd);
	if (problem())
		return (FAIL);
	free_and_null(token->argv[0]);
	token->argv[0] = file_name;
	return (SUCCESS);
}

static char	*gene_heredoc_file_name(void)
{
	static int	count = 0;
	char		*num;
	char		*file_name;

	while (1)
	{
		count++;
		num = ft_itoa(count);
		if (num == NULL)
			return (NULL);
		file_name = ft_strjoin("/tmp/heredoc_file", num);
		if (!file_name)
			break ;
		free(num);
		if (access(file_name, F_OK))
			break ;
	}
	if (file_name == NULL)
		return (NULL);
	return (file_name);
}

/* 
as long as this returns non-zero, we continue taking user input
to stop taking input, return zero
*/

static int	write_in_file(char *delimiter, int fd, int quoted)
{
	char	*input;

	input = NULL;
	input = readline("heredoc > ");
	if (!input)
		return (0);
	if (!ft_strcmp(input, delimiter) || d()->heredoc_interrupted)
		return (!free_string_and_return_yes(input));
	if (!quoted)
		input = heredoc_expand(input);
	if (problem())
		return (!free_string_and_return_yes(input));
	ft_putendl_fd(input, fd);
	return (free_string_and_return_yes(input));
}

static int	replace_old_stdin(int old_stdin)
{
	if (dup2(old_stdin, STDIN) == -1)
	{
		perror("dup2");
		d()->error = DUP_FAIL;
		safer_close(&old_stdin);
		return (FAIL);
	}
	safer_close(&old_stdin);
	return (SUCCESS);
}
