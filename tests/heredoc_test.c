
#include "minishell.h"

void	test(char *str)
{
	printf("%s\n", str);
	tokenize(str);
	classify_pipes_and_redirects(get_data()->tokens);
	expand_all();//
	split_tokens_with_unquoted_spaces();//
	classify_commands_and_args(get_data()->tokens);
	remove_quotes_from_all_tokens(get_data()->tokens);
	heredoc(get_data()->tokens);


	print_tokens(get_data()->tokens, 1);
	clear_all_tokens();
}

int	main(void)
{
	while (1)
	{
		char *input;
		input = readline("minishell> ");
		test(input);
	}
}
/* 
cat <<eof 
eof's type is HEREDOC

*/