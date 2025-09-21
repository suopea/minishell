
#include "tests.h"

void	print_tokens(t_token *list)
{
	int i = 0;
	if (!list)
	{
		printf("no tokens\n");
		return ;
	}
	while (list)
	{
		int string = 0;
		printf("Token number %i:\ntype: %i\nargc: %i\n", i, list->type, list->argc);
		if (list->argc > 0)
		{
			printf("argv: ");
			while (list->argv[string])
			{
				printf("'%s' ", list->argv[string]);
				string++;
			}
		}
		list = list->next;
		i++;
		printf("\n\n");
	}
	printf("\n\n");
}
