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



int	heredoc(t_token *token)
{
	
	char *input;
	
	int fd;

	while(token )
	{
		if(token->type == HEREDOC )
		{
			//delimiter = token->next; nono
			//HEREDOC 已经赋值给token->next，而不是当前token
			fd = open("temp.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if(fd == -1)
			{
				return FAIL;
			}
			while ( 1  )
			{
				printf("Found heredoc, delimiter: %s\n", token->argv[0]);
				input = readline("> ");

				if(input == NULL || ft_strcmp(input, token->argv[0]) == 0)
				{
					free(input);
					break;
				}
				write(fd, input, ft_strlen(input));
				free(input);
			}
			printf("another delimiter\n");
			close(fd);
		}
		token = token->next;
	}

	return (SUCCESS);
}

