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


// use standard library functions instead of libft ft_functions
//		(lets figure libft out later)
//
// don't worry about checking malloc failures

// to go to line number 42 in gdb, type "b 42" and then "c" 
// (you need to start the program first)
// b means Breakpoint and c means Continue

#include <bits/pthreadtypes.h>
#include <stdlib.h>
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

int	main(void)
{
		
	
}

t_data	*get_data(void)
{
	static t_data	data;

	return (&data);
}



/*	allocate a new token (new node)
 *	we don't put it into a linked list, only create a token/node
 *	we don't give any strings to it yet
 *	allocate argv (but not the strings themselves, only the array of strings)    */

t_token *create_token(int argc)
{
	// create and allocate a new token
	// set the type to NO_TYPE
	// set argc to the input

	// allocate argv using argc ( you can figure it out! I believe in you :3 )
	// allocate +1 for the null terminator
	// argc is the number of strings to be stored in argv

	// return the new token
}



/* create a token and put it in the end of the linked list */

t_token	*append_token(int argc)
{
	// create a token with create_token()
	// get the last token using get_last_token()
	// put the token you created next to the one you got from get_last_token
	// make sure it works even if the list is empty
	// return the new token
}




/* create and insert a token in the middle of the list
 * the new token will become the ->next of the "next_to_me" given to the function as a parameter  */

t_token	*insert_token(t_token *next_to_me, int argc)
{
	// create a token with create_token()
	//
	// put the new token next to next_to_me
	// what should new_token->next be?
	//
	// return the new token
}




/*	- remove the token from the linked list
 *	- we practised this! you can do it!
 *	- think about what happens if the token to be deleted is
 *		- the only one on the list
 *		- not the only one, but the last one
 *		- not the only one, but the first one (you need to change the pointer in t_data) */

void	delete_token(t_token *token)
{
	// get the list of tokens using get_data
	// loop the list until the next one is the same as the input
	// store the token to be removed so you don't lose it once it's removed
	// take the one after the one you remove the next of the one before it 
	// (you know what I mean)
	// free the token you removed
}



/* get and return the last token of the linked list in t_data */

t_token	*get_last_token(void)
{
	// get the list of tokens using get_data
	// loop the list until the next is null
	// return the token
}



/* you can use this in the next functions to free and null in one line */

void	free_and_null(void *ptr)
{
	free(ptr);
	ptr = NULL;
}



/* you give the function an array of strings (like argv) and you should 
 * free the strings
 * AND then free the array */

void	clear_array_of_strings(char **array)
{
	// loop through the array, looking for the null terminator
	// free and NULL every string (so array[0], array[1] and so on)
	// free and NULL the array (the (char **) pointer)
}



/* - remove and free all tokens
 * - free also all the strings in the argv of each token (using clear_array_of_strings)
 * - make the "tokens" variable in t_data NULL
 * - you need to figure out how to not get lost while removing the tokens
 * */
void	clear_all_tokens(void)
{
	// get the tokens with get_data
	// loop until the next one is NULL and for each token:
	// - use clear_array_of_strings
	// - free and null the token
}

