
#include "minishell.h"

void	test(char *input, int i)
{
	printf("%s (%i)\n", input, i);
	tokenize(input);
	classify_pipes_and_redirects(get_data()->tokens);
	expand_all();
	split_tokens_with_unquoted_spaces();
	classify_commands_and_args(get_data()->tokens);
	remove_quotes_from_all_tokens(get_data()->tokens);
	combine_command_with_args(get_data()->tokens);
	print_tokens(get_data()->tokens, -1);
	printf("%s\n\n", first_token_of_segment_at(i)->argv[0]);
	clear_all_tokens();
}

int	main(void)
{
	test("ls | rev", 0);
	test("ls | rev", 1);
	test("ls | rev | arst", 0);
	test("ls | rev | arst", 1);
	test("ls | rev | arst", 2);
}
