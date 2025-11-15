/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 10:22:54 by ssuopea           #+#    #+#             */
/*   Updated: 2025/11/15 13:32:31 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# include "../libft/libft.h"
# include "error_messages.h"
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdbool.h>
# include <signal.h>
# include <sys/wait.h>
# include <errno.h>
# include <sys/stat.h>

# define SUCCESS 1
# define FAIL 0
# define MOUTH 1
# define BUTT 0
# define STDIN 0
# define STDOUT 1
# define STDERR 2
# define YES 1
# define NO 0

typedef enum e_type
{
	NO_TYPE,
	INFILE,
	HEREDOC,
	COMMAND,
	ARGUMENT,
	OUTFILE,
	APPEND,
	PIPE,
}						t_type;

typedef enum e_error
{
	MALLOC_FAIL = 1,
	FORK_FAIL,
	MISSING_FILE,
	PIPE_FAIL,
	DUP_FAIL,
	OPEN_FAIL,
	INTERRUPTED,
	AMBIGUOUS,
}						t_error;

typedef struct s_token
{
	struct s_token		*next;
	t_type				type;
	int					argc;
	char				**argv;
}						t_token;

typedef struct s_env_token
{
	struct s_env_token	*next;
	char				*key;
	char				*value;
}						t_env_node;

typedef struct s_data
{
	t_token				*tokens;
	t_env_node			*env_list;
	char				**env_array;
	t_error				error;
	int					cmd_index;
	int					last_process;
	bool				heredoc_interrupted;
	int					old_butt;
	int					pipe[2];
	int					stored_streams[2];
	unsigned char		last_exit;
	char				*readline_line;
}						t_data;

/* parsing main flow */

int						syntax_is_correct(char *str);
int						tokenize(char *str);
int						classify_pipes_and_redirects(t_token *token);
int						expand_all(void);
int						split_tokens_with_unquoted_spaces(void);
int						classify_commands_and_args(t_token *token);
int						remove_quotes_from_all_tokens(t_token *token);
int						heredoc(t_token *token);
int						create_argv_for_every_cmd(void);

/* syntax */

int						syntax_error(char *str);
bool					syntax_fail_1(char *str);
bool					syntax_fail_2(char *str);
int						check_redirect_to_pipe(void);

/* expansion */

bool					is_legit_key(char *str);
void					check_for_ambiguous_redirects(void);
char					*extract_variable_and_append(
							char *in, char *out, size_t *pos);

/* builtins */

int						mini_echo(char **argv);
int						mini_cd(int argc, char **argv);
int						mini_pwd(void);
int						mini_env(char **envp);
int						mini_export(int argc, char **argv);
int						mini_unset(char **argv);
void					mini_exit(int argc, char **argv);
int						is_builtin(char *command);
void					execute_builtin(t_token *token);

/* execution */

int						execute(void);
void					execute_lonely_command(void);
int						apply_redirections_to_cmd_at(int index);
void					make_kids_and_let_them_play(int pipes_to_create);
void					adult_waits_for_the_last_child(void);

/* linked list */
t_token					*create_token(int argc);
t_token					*insert_token(t_token *token, int argc);
t_token					*append_token(int argc);
void					delete_token(t_token *token);

/* getters */

t_data					*d(void);
t_data					*get_data(void);
t_token					*first_token_of_segment_at(int index);
t_token					*cmd_at_index(int cmd_to_find);
t_token					*get_last_token(void);

/* path */

char					*figure_out_path(char *command, char **envp);
char					*get_path_from_env(char *command, char **envp);
char					*go_through_path_array(char *command,
							char **path_array);
char					*try_path(char *dir, char *cmd);

/* environment */

int						create_env_linked_list(char **envp);
int						rebuild_env_array_from_linked_list(t_env_node *env_node,
							char **env_array);
int						key_length(char *pair);
t_env_node				*create_variable(char *pair);
t_env_node				*find_variable(char *find_me);
char					*value_of(char *pair);
char					*mini_getenv(char *key);
void					try_to_find_and_delete_env_node(char *key);
void					delete_env_node(t_env_node *delete_me);
size_t					env_variable_count(void);
void					update_env_variable(char *key, char *value);

/* signals */

void					ignore_signals(void);
void					restore_default_signal_handlers(void);
void					init_signal_handlers(void);
void					install_heredoc_signal_handler(void);

/* errors */

int						no_problem(void);
int						problem(void);
int						prexit(
							char *a, char *b, char *c, int exit);

/* files */

void					safer_close(int *fd);
void					remove_heredoc_files(t_token *token);
int						is_directory(char *name);

/* strings */
char					*alloc_append(char *old, char *new, size_t len);
int						is_blank(char c);
int						is_operator(char c);
int						maybe_toggle_quote(char c, char *quote);
void					remove_quotes(char *str);
bool					in_alpha_order(char *a, char *b);
bool					is_valid_key(char *key);
bool					is_a_number(char *str);
int						has_unquoted_spaces(char *str);
void					clear_just_the_strings(char **array);

/* expansion */

char					*heredoc_expand(char *word);

/* free and exit */

void					close_pipes(void);
void					close_pipes_and_exit(void);
void					clear_env_list(t_env_node *node);
void					free_all_and_exit(void);
t_token					*clear_these_tokens(t_token *token);
void					clear_all_tokens(void);
void					clear_array_of_strings(char **array);
void					free_and_null(void *ptr);

/* testing */

void					print_tokens(t_token *list, int level);

/* others */

int						is_a_redirect(t_token *token);
bool					detect_shenanigans(void);

/* just here to make functions shorter */

bool					free_token_and_return_yes(t_token *free_me);
bool					free_string_and_return_yes(char *free_me);
int						free_return(char *to_free, int code);

#endif
