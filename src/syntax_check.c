/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 17:22:32 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/20 18:25:23 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

# define SYNTAX_EMPTY "say something"
# define SYNTAX_ONLY_OPERATORS "I have no words"
# define SYNTAX_START_PIPE "can't start with a pipe"
# define SYNTAX_END_PIPE "can't end with a pipe"
# define SYNTAX_OPERATORS_ROW "two operatooooooors dun dun duu didi du twoooooooo ... operators in a row"
# define SYNTAX_REDIRECT_TO_PIPE "can't redirect to a pipe"
# define SYNTAX_END_REDIRECT "bash has the patience to wait for your redirect, minishell doesn't"
# define SYNTAX_UNCLOSED "don't leave me hanging"

int	syntax_error(char *str)
{
	printf("syntax terror: %s\n\n", str);
	return (1);
}

int	is_empty(char *str)
{
	while (*str == ' ')
		str++;
	if (!*str)
		return (syntax_error(SYNTAX_EMPTY));
	return (0);
}

int	syntax_is_correct(char *str)
{
	if (is_empty(str))
		return (0);
	return (1);
}


void	test(char *str)
{
	printf("'%s'\n", str);
	syntax_is_correct(str);

}

int	main(void)
{
	printf("\n----  SHOULD GIVE ERRORS  ----\n\n");

	// printf("\n  null\n\n");
	// test(NULL);

	printf("\n  empty\n\n");
	test("");
	test("   ");

	printf("\n  only operators\n\n");
	test("<");
	test("  <  ");
	test(">");
	test(">   ");
	test("    >");
	test(">>");
	test("<<");
	test("   >>");
	test("   <<");
	test(">>   ");
	test("<<   ");

	printf("\n  starts or ends with a pipe\n\n");
	test("| ls");
	test("   | ls  ");
	test("|");
	test("   |");
	test("ls |");
	test("ls |   ");

	printf("\n  too many operators in a row\n\n");
	test(">>>file");
	test("ls || rev");
	test("ls > >file");
	test("ls > < file");
	test("ls >> <file");
	test("ls >> <<eof");
	test("ls >> < file");
	test("ls >> << eof");

	printf("\n  redirection before pipe\n\n");
	test("ls <| rev");
	test("ls >| rev");
	test("ls >>| rev");
	test("ls <<| rev");

	printf("\n  ending in redirection operator\n\n");
	test("cat <<");
	test("cat <");
	test("cat >");
	test("cat >>");
	test("cat <<  ");
	test("cat <	");
	test("cat >  ");
	test("cat >>   ");

	printf("\n  unclosed quote\n\n");
	test("unclosed ' quote");
	test("unclosed \" quote");
	test("unclosed \"'' quote");
	test("unclosed '\"\" quote");
	test("unclosed '\"\"'' quote");
	test("unclosed '\"'\" quote");


	printf("\n\n----  SHOULD BE FINE  ----\n\n");

	test("ls |>file rev");
	test("ls");
	test("<file");
	test(">file");
	test("    echo  hello   everyone   ");
	test("ls >>file");
	test("ls >> file");
	test("ls << eof");
	
	test("echo '  |'");
	test("echo '>>>'");
	test("echo '<|'");
	test("echo '||'");
	test("echo '> >'");
	test("echo 'thing <'");
	test("echo '\"'");


}
