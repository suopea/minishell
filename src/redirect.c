/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 10:16:39 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/06 15:46:13 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	redirect(t_token *token);
static int	is_a_redirect(t_token *token);
static int	open_file(char *filename, int type);

int	apply_redirections_to_cmd_at(int index)
{
	t_token	*token;

	token = first_token_of_segment_at(index);
	while (token && token->type != PIPE && no_problem())
	{
		if (is_a_redirect(token))
			redirect(token);
		token = token->next;
	}
	if (no_problem())
		return (SUCCESS);
	return (FAIL);
}

// open file
// if open is successful, dup
// if dup is successful, continue

static int	redirect(t_token *token)
{
	int	fd;
	int	dup_result;

	if (!token->argv[0] || token->argv[1])
		return (print_error_and_set_exit("ambiguous redirect", NULL, NULL, 1));
	fd = open_file(token->argv[0], token->type);
	if (fd == -1)
		return (FAIL);
	if (token->type == INFILE || token->type == HEREDOC)
		dup_result = dup2(fd, STDIN);
	if (token->type == OUTFILE || token->type == APPEND)
		dup_result = dup2(fd, STDOUT);
	safer_close(&fd);
	if (dup_result == -1)
	{
		d()->error = DUP_FAIL;
		return (FAIL);
	}
	return (SUCCESS);
}

static int	open_file(char *filename, int type)
{
	int	fd;

	if (type == INFILE || type == HEREDOC)
		fd = open(filename, O_RDONLY);
	if (type == OUTFILE)
		fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (type == APPEND)
		fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0664);
	if (fd == -1)
		d()->error = OPEN_FAIL;
	return (fd);
}

static int	is_a_redirect(t_token *token)
{
	return (token->type == INFILE || token->type == OUTFILE
		|| token->type == APPEND || token->type == HEREDOC);
}
