
#include "minishell.h"

void print_env(char **envp);

int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	create_env_linked_list(envp);
	print_env(envp);
}

void print_env(char **envp)
{
	t_env_token	*token = d()->env;

	while (*envp && token)
	{
		printf("%s\n", *envp);
		printf("key '%s'\nvalue '%s'\n\n", token->key, token->value);
		envp++;
		token = token->next;
	}
}
