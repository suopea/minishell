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

int	heredoc(t_token *token)
{
	char	*input;
	int		fd;

	while (token)
	{
		if (token->type == HEREDOC)
		{
			fd = open("temp.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd == -1)
				return (FAIL);
			while (1)
			{
				printf("Found heredoc, delimiter: %s\n", token->argv[0]);
				if (find_two_double_q(token->argv[0], '\"'))
					remove_quotes(token->argv[0]);
				input = readline("> ");
				if (input == NULL || ft_strcmp(input, token->argv[0]) == 0)
				{
					free(input);
					break ;
				}
				write(fd, input, ft_strlen(input));
				write(fd, "\n", 1);
				free(input);
			}
			printf("another delimiter\n");
			close(fd);
		}
		token = token->next;
	}
	return (SUCCESS);
}
