# their's github link

[1. Swoorup's minishell](https://github.com/Swoorup/mysh)

[2. zstenger93's minishell](https://github.com/zstenger93/minishell)

[3. Yutong's minishell](https://github.com/pure-forest/42_minishell)

[4. Axel's minishell](https://github.com/datagore/minishell)

[5. LeeRichi's minishell](hhttps://github.com/LeeRichi/bash_clone/tree/ba117d59695318291109c033d1cfd48420cd7571)

[6. Boris's minishell](https://github.com/barlukh/42-minishell)

[7. Eve's minishell](https://github.com/EvAvKein/hive_minishell)

[8. Danny's minishell](https://github.com/hyun-1324/minishell)

[9. Lily's minishell](https://github.com/novth17/42-minishell)

[10. Yuxin's minishell](https://github.com/Yuxin29/minishell)


# analysis

## eve

- the prompt prints out the working directory, I guess that's not required

### questions

- what's `parsing->midparse_noded`
- what's a "segment"
- what the hell is going on in `parsing()`

### structs

#### tokens (linked list)

```c
	t_node_type		type;
	int				argc;
	char			**argv; //either arguments, or the contents of a redirection token
	int				fd;
```

when freeing nodes, you need to free the argv's and close file descriptors

#### t_shell

```c
	char			pid[20];
	char			**env;
	char			*working_dir;
	t_node			*nodes;
	bool			heredoc_aborted;
	int				last_exit_status;
	t_og_sigacts	og_sigacts;
	t_exec			exec;
```

### parsing

there is a struct containing parsing related stuff

```c
	char	*input;
	size_t	i;
	t_node	*node_before_command;
	t_node	*command_node;
	size_t	midparse_nodes;
	bool	piping;
	char	**dir_content;
```

first everything in the struct is initialized (`input` is the only argument to the parsing function)

```c
	parse = (t_parsing){.i = 0, .input = input, .node_before_command = NULL,
		.command_node = NULL, .midparse_nodes = 0, .piping = false};
```

To help functions that need to know if we are in quotes or not, there is a function `toggle_quote_by_c` that is given a character and a pointer to a flag. When the flag is not set, the function will set the flag to a quote when it encounters one, and unset it when a matching quote is found. It returns a bool telling if the flag was changed or not.

The first step of parsing is `delete_void_expansion`, which removes (replaces with spaces) $ expansions that would result in no value

#### the parsing loop

the input string gets turned into a linked list of tokens, which then get sorted to first have infiles and heredocs, then commands and lastly outfiles and appends

- skip spaces
- give the token list to `node_before_command` and move to the last node
- reset `midparse_nodes` and `command_node` (???)
- there's a pretty wild if statement in the `parsing()` function
- I have mostly no idea what's going on here
