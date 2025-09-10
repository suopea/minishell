#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>

int	main(void)
{
	char *the_line;

	while (1)
	{
		the_line = readline("tell me a secret\n");
		printf("I won't tell anyone that %s\n", the_line);
		// free(the_line);
	}
	the_line = malloc(8);
}

/*
* you need to compile with -lreadline
* */
