
#include "minishell.h"

void	test(char *str)
{
	if (is_valid_key(str))
		printf("%s: valid\n", str);
	else
		printf("%s: not valid\n", str);
}


int	main(void)
{
	test("word");
	test("WORD");
	test("word123");
	test("under_score");
	test("_under_score");

	test("wo###rd");
	test("wo&|?#@rd");
	test("123word");
	test("");
}
