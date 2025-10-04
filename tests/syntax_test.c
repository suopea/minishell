#include "minishell.h"

void	test(char *str)
{
	printf("'%s'\n", str);
	syntax_is_correct(str);

}

int	main(void)
{
	printf("\n----  SHOULD GIVE ERRORS  ----\n\n");

	printf("\n  unclosed quote\n\n");
	test("unclosed ' quote");
	test("unclosed \" quote");
	test("unclosed \"'' quote");
	test("unclosed '\"\" quote");
	test("unclosed '\"\"'' quote");
	test("unclosed '\"'\" quote");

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

	printf("\n  < > or > <\n\n");
	test("echo < >");
	test("echo >   <  ");
	test("echo<>");
	test("echo><");

	printf("\n  starts or ends with a pipe\n\n");
	test("| ls");
	test("   | ls  ");
	test("|");
	test("   |");
	test("ls |");
	test("ls |   ");

	printf("\n  too many operators in a row\n\n");
	test(">>>file");
	test("ls > >file");/////////
	test("ls > < file");
	test("ls >> <file");
	test("ls >   < file");
	test("ls >>   <file");
	test("ls >>  <<eof");
	test("ls >> < file");
	test("ls >> << eof");

	printf("\n two pipes in a row\n\n");
	test("ls || rev");
	test("ls |    | rev");

	printf("\n  redirection before pipe\n\n");
	test("ls <| rev");
	test("ls >| rev");
	test("ls <  | rev");
	test("ls >  | rev");
	test("ls >>    | rev");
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

	test("<in | cat");
	test("<    in | cat	");
	test(">    out   | cat");
	test("one two > out three   | cat");
}
