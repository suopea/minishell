
#include "minishell.h"

void	test(char *str)
{
	printf("%s\n", str);
	tokenize(str);
	classify_pipes_and_redirects(get_data()->tokens);
	print_tokens(get_data()->tokens, 1);
	clear_all_tokens();
}

int	main(void)
{
	test("");
	test("ls");
	test("echo this");
	test("echo this > file");
	test("echo this >file");
	test("echo this>file");
	test("echo this> file");
	test("   ls   ");
	test("echo this <<file");
	test("echo this <<  file");
	test("echo this>> file");
	test("echo \"this << file\"");
	test("echo 'this << file'");
	test("<file >file ");
	test(" <file >  file");
	test("< file >  file");
	test("cd \"\"test");
	test("cd \"A\"\"B\"test");
	test("cd \"\" test");
	test("cat <file|grep word");
	test("cat <file|<grep word");
	
	while (1)
	{
		char *input;
		input = readline("> ");
		tokenize(input);
		classify_pipes_and_redirects(get_data()->tokens);
		print_tokens(get_data()->tokens, 1);
		clear_all_tokens();
	}
}
