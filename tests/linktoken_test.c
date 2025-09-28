
#include "minishell.h"
#include "tests.h"


void	test(char *str)
{
	printf("\033[0;37m|\033[0;0m%s\033[0;37m|\033[0;0m\n", str);
	tokenize(str);
	print_tokens(get_data()->tokens, 2);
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
}
