
#include "minishell.h"
#include <stdio.h>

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

}
