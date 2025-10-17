/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:22:54 by ssuopea           #+#    #+#             */
/*   Updated: 2025/10/17 10:30:31 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "../libft/libft.h"
# include "error_messages.h"
# include <readline/readline.h>
#include <readline/history.h>
# include <stdbool.h>
# include <sys/wait.h>

# define SUCCESS 1
# define FAIL 0
# define MOUTH 1
# define BUTT 0
# define STDIN 0
# define STDOUT 1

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

typedef enum	e_error
{
	MALLOC_FAIL = 1,
	FORK_FAIL,
	MISSING_FILE,
	PIPE_FAIL,
	DUP_FAIL,
}	t_error;

typedef struct	s_token
{
	struct s_token	*next;
	t_type			type;
	int				argc;
	char			**argv;
}	t_token;

/*

cmd_index tells the process which of the commands it's supposed to run

*/

typedef struct	s_data
{
	t_token	*tokens;	
	t_error	error;
	char	**argv;
	char	**envp;
	int		cmd_index;
	int		last_process;
	int		old_butt;
	int		pipe[2];
}	t_data;

t_data	*d(void);
t_data	*get_data(void);

/* parsing main flow */

int	syntax_is_correct(char *str);
int	tokenize(char *str);
int	classify_pipes_and_redirects(t_token *token);
int	expand_all(void);
int	split_tokens_with_unquoted_spaces(void);
int	classify_commands_and_args(t_token *token);
int	remove_quotes_from_all_tokens(t_token *token);
int	heredoc(t_token *token);
int	combine_command_with_args(t_token *token);

/* execution main flow */

int		execute(void);
void	execute_lonely_command(void);
void	make_kids_and_let_them_play(int pipes_to_create);

/* linked list */
void	append_token_and_add_text(char *str, size_t *i, size_t len);
t_token	*get_last_token(void);
t_token *create_token(int argc);
t_token	*insert_token(t_token *token, int argc);
t_token	*append_token(int argc);
void	delete_token(t_token *token);
void	clear_all_tokens(void);
void	clear_array_of_strings(char **array);
void	free_and_null(void *ptr);
t_token	*cmd_at_index(int cmd_to_find);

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
