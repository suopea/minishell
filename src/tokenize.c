/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 17:42:51 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/11 17:43:09 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../libft/libft.h"
#include <string.h>

int	is_blank(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

int is_operator(char c)
{
	return(!!ft_strchr("<>|", c));
}

void	add_token(char *str, size_t *i, size_t len)
{
	write(1, str + *i, len);
	write(1, ", ", 2);
	*i += len;
}

size_t	word_length(char *str)
{
	int i;

	i = 0;
	while (str[i] && !is_blank(str[i]) && !is_operator(str[i]))
		i++;
	return (i);
}

void	word_or_operator(char *str, size_t *i)
{
	while (is_blank(str[*i]))
		*i += 1;
	if (is_operator(str[*i]))
	{
		if (str[*i + 1] == str[*i])
			add_token(str, i, 2);
		else
			add_token(str, i, 1);
	}
	else
	{
		add_token(str, i, word_length(str + *i));
	}
}

// assuming the input is already checked for syntax errors
void	tokenize(char *str)
{
	size_t	i;

	i = 0;
	if (!str || !*str)
		return ;
	while (i < strlen(str))	
		word_or_operator(str, &i);
}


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
