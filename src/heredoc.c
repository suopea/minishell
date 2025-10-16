/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/02 15:54:29 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/02 15:55:08 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h>

char	*gene_heredoc_file_name(void)
{
	static int	count = 0;
	char		*num;
	char		*file_name;

	count++;
	num = ft_itoa(count);
	if (num == NULL)
		return (FAIL);
	file_name = ft_strjoin("/tmp/heredoc_file", num);
	if (file_name == NULL)
		return (FAIL);
	free(num);
	return (file_name);
}

int	find_two_double_q(const char *s, int c)
{
	int	i;
	int	num;

	if (!s)
		return (0);
	i = 0;
	num = 0;
	c = (unsigned char)c;
	while (s[i])
	{
		if (s[i] == c)
		{
			num++;
			if (num == 2)
				return (1);
		}
		i++;
	}
	return (0);
}

int	write_in_file(t_token *token, char *input, int fd, char *file_name)
{
	printf("Found heredoc, delimiter: %s\n", token->argv[0]);
	if (find_two_double_q(token->argv[0], '\"'))
		remove_quotes(token->argv[0]);
	input = readline("> ");
	if (input == NULL || ft_strcmp(input, token->argv[0]) == 0)
	{
		free(input);
		return (FAIL);
	}
	write(fd, input, ft_strlen(input));
	write(fd, "\n", 1);
	free(input);
	return (SUCCESS);
}

int	heredoc(t_token *token)
{
	char	*input;
	int		fd;
	char	*file_name;

	while (token)
	{
		if (token->type == HEREDOC)
		{
			file_name = gene_heredoc_file_name();
			if (file_name == NULL)
				return (FAIL);
			fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd == -1)
				return (FAIL);
			while (write_in_file(token, input, fd, file_name))
				;
			close(fd);
			free(token->argv[0]);
			token->argv[0] = file_name;
		}
		token = token->next;
	}
	return (SUCCESS);
}
