
#include "tests.h"

int	main(void)
{
	while (1)
	{
		char *input;
		input = readline("> ");
		tokenize(input);
		print_tokens(get_data()->tokens, 0);
		clear_all_tokens();
	}
}
