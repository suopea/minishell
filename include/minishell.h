/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:22:54 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/05 17:13:49 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "../libft/libft.h"
# include "error_messages.h"
# include <readline/readline.h>
# include <stdbool.h>
# include <sys/wait.h>

# define SUCCESS 1
# define FAIL 0

typedef enum	e_type
{
	NO_TYPE,
	INFILE,
	HEREDOC,
	COMMAND,
	ARGUMENT,
	OUTFILE,
	APPEND,
	PIPE,
}	t_type;

typedef enum	e_error // todo remove ZERO
{
	ZERO,
	MALLOC_FAIL,
	FORK_FAIL,
}	t_error;

typedef struct	s_token
{
	struct s_token	*next;
	t_type			type;
	int				argc;
	char			**argv;
}	t_token;

typedef struct	s_data
{
	t_token	*tokens;	
	t_error	error;
	char	**argv;
	char	**envp;
}	t_data;

/* parsing main flow */

int	syntax_is_correct(char *str);
int	tokenize(char *str);
int	classify_pipes_and_redirects(t_token *token);
int	expand_all(void);
int	split_tokens_with_unquoted_spaces(void);
int	classify_commands_and_args(t_token *token);
int	remove_quotes_from_all_tokens(t_token *token);
int	heredoc(void);
int	combine_command_with_args(t_token *token);

/* execution main flow */

int	execute(void);

/* linked list */
void	append_token_and_add_text(char *str, size_t *i, size_t len);
t_data	*get_data(void);
t_token	*get_last_token(void);
t_token *create_token(int argc);
t_token	*insert_token(t_token *token, int argc);
t_token	*append_token(int argc);
void	delete_token(t_token *token);
void	clear_all_tokens(void);
void	clear_array_of_strings(char **array);
void	free_and_null(void *ptr);

/* path */

char		*figure_out_path(char *command, char **envp);
char		*get_path_from_env(char *command, char **envp);
char		*go_through_path_array(char *command, char **path_array);
char		*try_path(char *dir, char *cmd);

/* helpers */
int		maybe_toggle_quote(char c, char *quote);

/* strings */
char	*alloc_append(char *old, char *new, size_t len);
int		is_blank(char c);
int		is_operator(char c);
void	remove_quotes(char *str);

/* testing */  // EVAL remove
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void	print_tokens(t_token *list, int level);

#endif
