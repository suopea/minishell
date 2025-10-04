
#include "minishell.h"

void	test(char *str)
{
	printf("%s\n", str);
	tokenize(str);
	classify_pipes_and_redirects(get_data()->tokens);
	expand_all();
	split_tokens_with_unquoted_spaces();
	classify_commands_and_args(get_data()->tokens);
	remove_quotes_from_all_tokens(get_data()->tokens);
	combine_command_with_args(get_data()->tokens);
	print_tokens(get_data()->tokens, 1);
	clear_all_tokens();
}

int	main(void)
{
	test("echo a b c");
	test("test <in a >out b >>app c");
	test("test <in a >out b >>app c | test <in2 a >out2 b >>app2 c");
	test(">out test <in a b");
	test("<in >out");
	
	
	while (1)
	{
		char *input;
		input = readline("> ");
		tokenize(input);
		classify_pipes_and_redirects(get_data()->tokens);
		expand_all();
		split_tokens_with_unquoted_spaces();
		classify_commands_and_args(get_data()->tokens);
		remove_quotes_from_all_tokens(get_data()->tokens);
		combine_command_with_args(get_data()->tokens);
		print_tokens(get_data()->tokens, 1);
		clear_all_tokens();
	}
}
