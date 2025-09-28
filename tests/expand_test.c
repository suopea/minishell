
#include "minishell.h"
#include "tests.h"

void	test(char *str)
{
	printf("%s\n", str);
	tokenize(str);
	classify_pipes_and_redirects(get_data()->tokens);
	expand_all();
	print_tokens(get_data()->tokens, 1);
	clear_all_tokens();
}

int	main(void)
{
	test("echo xxx\"$USER\"");
	test("echo \"$USER\"xxx");
	test("echo $USER$USER");
	test("echo $USER$SHELLxxx");
	test("echo $USERxxx$USER");
	test("echo 'xx$US'ER");
	test("echo \"$USER\"");
	test("echo \'$USER\'");
	test("");
	test("ls");
	test("echo this");
	test("echo this > file");
	test("echo this >file");
	test("echo $USER");
	test("echo xxx$USER");
	test("echo hello >file");
	test("echo hello >file | rev");
	test("ech$x");
	
	
	while (1)
	{
		char *input;
		input = readline("> ");
		tokenize(input);
		classify_pipes_and_redirects(get_data()->tokens);
		expand_all();
		print_tokens(get_data()->tokens, 1);
		clear_all_tokens();
	}
}
