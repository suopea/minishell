
#include "minishell.h"

void	print_tokens(t_token *list, int level)
{
	char *types[] = {"no type", "infile", "heredoc", "command", "argument", "outfile", "append", "pipe"};
	int i = 0;
	int string = 0;
	if (!list)
	{
		printf("no tokens\n\n");
		return ;
	}

	while (list && level == -1)
	{
		printf("%s ", list->argv[0]);
		list = list->next;
	}

	/*  just the first words   */
	while (list && level == 0)
	{
		printf("%s", list->argv[0]);
		printf("\033[0;37m|\033[0;0m");
		list = list->next;
	}

	while (list && level == 1)
	{
		string = 0;
		printf("    %s:\t", types[list->type]);
		while (list->argv[string])
		{
			printf("'%s' ", list->argv[string]);
			string++;
		}
		list = list->next;
		printf("\n");
	}

	while (list && level == 2)
	{
		string = 0;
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
	printf("\n");
}
