/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:54:29 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 12:46:07 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>
#include <stdio.h>

char	*gene_heredoc_file_name(void)
{
	static int	count = 0;
	char		*num;
	char		*file_name;

	while (1)
	{
		count++;
		num = ft_itoa(count);
		if (num == NULL)
			return (FAIL);
		file_name = ft_strjoin("/tmp/heredoc_filee", num);
		free(num);
		if (access(file_name, F_OK) != 0)
			break ;
	}
	if (file_name == NULL)
		return (FAIL);
	return (file_name);
}

int	write_in_file(char *delimiter, int fd)
{
	char	*input;
	int		quoted;

	input = NULL;
	if (ft_strchr(delimiter, '\'') || ft_strchr(delimiter, '\"'))
		quoted = YES;
	else
		quoted = NO;
	remove_quotes(delimiter);
	input = readline("heredoc> ");
	if (input == NULL || ft_strcmp(input, delimiter) == 0
		|| d()->heredoc_interrupted)
	{
		free_and_null(input);
		return (FAIL);
	}
	if (!quoted)
		input = heredoc_expand(input);
	write(fd, input, ft_strlen(input));
	write(fd, "\n", 1);
	free_and_null(input);
	return (SUCCESS);
}

static void	replace_old_stdin(int old_stdin)
{
	if (dup2(old_stdin, STDIN) == -1)
		perror("dup2");
	safer_close(&old_stdin);
}

static int	do_heredoc_thing(t_token *token, int old_stdin)
{
	int		fd;
	char	*file_name;

	file_name = gene_heredoc_file_name();
	if (file_name == NULL)
	{
		replace_old_stdin(old_stdin);
		return (FAIL);
	}
	fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		replace_old_stdin(old_stdin);
		return (FAIL);
	}
	while (write_in_file(token->argv[0], fd))
		;
	close(fd);
	free_and_null(token->argv[0]);
	token->argv[0] = file_name;
	return (SUCCESS);
}

int	heredoc(t_token *token)
{
	int	old_stdin;

	install_heredoc_signal_handler();
	d()->heredoc_interrupted = false;
	old_stdin = dup(STDIN);
	if (old_stdin < 0)
		return (FAIL);
	while (token && !d()->heredoc_interrupted)
	{
		if (token->type == HEREDOC && token->argv[0])
			do_heredoc_thing(token, old_stdin);
		token = token->next;
	}
	if (d()->heredoc_interrupted)
		replace_old_stdin(old_stdin);
	safer_close(&old_stdin);
	if (no_problem())
		return (SUCCESS);
	return (FAIL);
}

void	remove_heredoc_files(t_token *token)
{
	while (token)
	{
		if (token->type == HEREDOC && token->argv[0])
		{
			if (unlink(token->argv[0]) == -1)
				perror("unlink heredoc file failed");
		}
		token = token->next;
	}
}
