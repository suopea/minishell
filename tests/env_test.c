
#include "minishell.h"

static void print_env(char **envp);
static void	print_envp(char **envp);

int	main(int argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	create_env_linked_list(envp);
	if (false)
		print_env(envp);
	rebuild_env_array_from_linked_list(d()->env_list, d()->env_array);
	print_envp(d()->env_array);
}

static void	print_envp(char **envp)
{
	while (*envp)
	{
		printf("%s\n", *envp);
		envp++;
	}
}

static void print_env(char **envp)
{
	t_env_node	*token = d()->env_list;

	while (*envp && token)
	{
		printf("%s\n", *envp);
		printf("key '%s'\nvalue '%s'\n\n", token->key, token->value);
		envp++;
		token = token->next;
	}
}
