
#include "minishell.h"
#include <stdbool.h>

void	test(char *a, char *b, bool correct)
{
	if (is_in_alpha_order(a, b) == correct)
		printf("'%s', '%s'  ok\n", a, b);
	else
		printf("'%s', '%s'  KO\n", a, b);
}

int	main(void)
{
	test("abc", "aba", false);
	test("abc", "abd", true);
	test("abc", "ABC", false);
	test("ABC", "abc", true);

}
