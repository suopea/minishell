
#include "minishell.h"

int	main(void)
{
	printf("adding one token...\n\n");
	t_token	*token = append_token(2);
	token->argv[0] = strdup("one");
	token->argv[1] = strdup("two");
	print_tokens(get_data()->tokens, 0);

	if (get_data()->tokens == get_last_token())
		printf("get_last_token works\n\n");
	else
		printf("there is a problem with get_last_token with only one token in the list\n\n");

	printf("adding another one...\n\n");
	token = append_token(2);
	token->argv[0] = strdup("three");
	token->argv[1] = strdup("four");
	print_tokens(get_data()->tokens, 0);

	printf("adding another one... (there should be three after this)\n\n");
	token = append_token(2);
	token->argv[0] = strdup("five");
	token->argv[1] = strdup("six");
	print_tokens(get_data()->tokens, 0);

	printf("removing the first one...\n\n");
	delete_token(get_data()->tokens);
	print_tokens(get_data()->tokens, 0);

	printf("removing the last one from list of two...\n\n");
	delete_token(get_last_token());
	print_tokens(get_data()->tokens, 0);

	printf("removing the lonely token...\n\n");
	delete_token(get_data()->tokens);
	
	printf("adding four tokens...\n\n");
	token = append_token(2);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("first");
	token = append_token(2);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("second");
	token = append_token(2);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("third");
	token = append_token(2);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("fourth");
	print_tokens(get_data()->tokens, 0);

	printf("adding a token as the third one...\n");
	printf("(the inserted token should be between the second and third token)\n\n");
	token = insert_token(get_data()->tokens->next, 3);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("inserted");
	token->argv[2] = strdup("token");
	print_tokens(get_data()->tokens, 0);

	printf("deleting all tokens...\n\n");
	clear_all_tokens();
	print_tokens(get_data()->tokens, 0);
	printf("heyyyy at least you didn't segfault! (:\n\n");

}
