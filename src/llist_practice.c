/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/15 14:33:19 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/15 15:52:47 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef enum	e_type
{
	NO_TYPE,
	COMMAND,
	HEREDOC,
	IN,
	OUT,
	new,
}	t_type;

typedef struct	s_token
{
	struct s_token	*next;
	t_type			type;
	int				argc;
	char			**argv;
}	t_token;

typedef struct	s_data
{
	t_token	*tokens;	
}	t_data;

t_data	*get_data(void);
t_token	*get_last_token(void);
t_token *create_token(int argc);
t_token	*insert_token(t_token *token, int argc);
t_token	*append_token(int argc);
void	delete_token(t_token *token);
void	clear_all_tokens(void);
void	clear_array_of_strings(char **array);
void	free_and_null(void *ptr);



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

int	main(void)
{
	printf("adding one token...\n\n");
	t_token	*token = append_token(2);
	token->argv[0] = strdup("one");
	token->argv[1] = strdup("two");
	print_tokens(get_data()->tokens);

	if (get_data()->tokens == get_last_token())
		printf("get_last_token works\n\n");
	else
		printf("there is a problem with get_last_token with only one token in the list\n\n");

	printf("adding another one...\n\n");
	token = append_token(2);
	token->argv[0] = strdup("three");
	token->argv[1] = strdup("four");
	print_tokens(get_data()->tokens);

	printf("adding another one... (there should be three after this)\n\n");
	token = append_token(2);
	token->argv[0] = strdup("five");
	token->argv[1] = strdup("six");
	print_tokens(get_data()->tokens);

	printf("removing the first one...\n\n");
	delete_token(get_data()->tokens);
	print_tokens(get_data()->tokens);

	printf("removing the last one from list of two...\n\n");
	delete_token(get_last_token());
	print_tokens(get_data()->tokens);

	printf("removing the lonely token...\n\n");
	delete_token(get_data()->tokens);
	
	printf("adding three tokens...\n\n");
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
	print_tokens(get_data()->tokens);

	printf("adding a token as the third one...\n");
	printf("(the inserted token should be between the second and third token)\n\n");
	token = insert_token(get_data()->tokens->next, 3);
	token->argv[0] = strdup("the");
	token->argv[1] = strdup("inserted");
	token->argv[2] = strdup("token");
	print_tokens(get_data()->tokens);

	printf("deleting all tokens...\n\n");
	clear_all_tokens();
	print_tokens(get_data()->tokens);
	printf("heyyyy at least you didn't segfault! (:\n\n");


}

t_data	*get_data(void)
{
	static t_data data;

	return (&data);
}


//创建一个token，分配内存并且初始化。
t_token *create_token(int argc)
{
	t_token *new_token;
    new_token = calloc(1, sizeof(t_token));
    new_token->next = NULL;
    new_token->argc = argc;
    new_token->argv = calloc(1, sizeof(char*) * (argc + 1));
    new_token->type = NO_TYPE;
    return (new_token);
}

t_token	*get_last_token(void)
{
    t_token *token = get_data()->tokens;
   
     /* 如果token == NULL），直接判断 token->next，程序会崩溃。
    因为空指针（NULL）没有 next 成员。访问 token->next 时，token 是 NULL，会导致Segmentation Fault。只有先判断token不为空，才能访问token->next。*/
    while(token && token->next)
        token = token->next;
    return token;
}

t_token	*append_token(int argc)
{
	t_token *new_token = create_token(argc);
    t_token *last = get_last_token();
    if(!last)
    {
        get_data()->tokens = new_token;
        return new_token;
    }
    new_token->next = NULL;
    last->next = new_token;
    return new_token;
	
}



void	delete_token(t_token *delete_me)
{
	t_token *tokens = get_data()->tokens;
    



}



t_token	*insert_token(t_token *next_to_me, int argc)
{
	
}


void	free_and_null(void *ptr)
{
	free(ptr);
	ptr = NULL;
}


void	clear_array_of_strings(char **array)
{
	int i = 0;
    while(array[i])
    {
        free(array[i]);
        array[i] = NULL;
        i++;
    }
    free(array);
    array = NULL;

}


void	clear_all_tokens(void)
{

	
}

