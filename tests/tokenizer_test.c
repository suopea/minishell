
#include "minishell.h"
#include <stdio.h>

void	add_token(char *str, size_t *i, size_t len)
{
	write(1, str + *i, len);
	printf("\033[0;37m|\033[0;0m");
	fflush(stdout);
	*i += len;
}

void	test(char *str)
{
	printf("'%s'\n", str);
	tokenize(str);
	printf("\n\n");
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
}
