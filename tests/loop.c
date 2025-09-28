
#include "minishell.h"

int	main(void)
{
	while (1)
	{
		char *input;
		input = readline("> ");
		tokenize(input);
		print_tokens(get_data()->tokens, 1);
		clear_all_tokens();
	}
}
