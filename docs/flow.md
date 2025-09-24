# in general

- initialize
    - handle signals
    - initialize environment
- non interactive mode (istty)
- print the prompt
- parse
    - validation, syntax check
        - all spaces?
        - starts with pipe?
        - two or more pipes in a row
        - two or more operators in a row
        - redirection at end of line
    - split into tokens
        - figure out the type of the token
    - do something with heredoc
    - quotes expansion
        - dollar signs expansion
        - `$?`
        - environment variables
- turning the arguments for commands into argc and argv
- do something with exit codes
- execute
    - fork
    - do something with pipes
    - do something with redirections
    - builtins
- print some error messages
- free stuff
- draw the rest of the fucking owl

# parsing

## order of operations

in goes a string

1. turn the string into tokens (words or operators)
2. remove the operators, so turn groups of 
    - redirects into redirection types and filenames
    - heredocs into the delimiter?
	- pipes into pipes
	- everything else to words
3. expansions
4. remove quotes
5. turn words into argc and argv
6. get input for heredoc, expanding stuff inside

- expansion must happen before creating argument vector
- expansions must happen before quotes get removed
- expansions must happen before operators get combined with filenames (or do they? the operator is removed)

out comes a linked list of chunks, for example
 type: command, argc: 3, argv: 'echo', 'hello', 'everyone'
 type: outfile, argc: 1, argv: 'file.txt'
 type: pipe, argc: 0, argv: NULL

```

echo word > infile another | rev "aa"$USER

echo word >infile another PIPE rev "aa"USER

>infile echo word another PIPE rev

>infile echo,word,another PIPE rev


```

## tokenization

a token is:
- an operator `< > << >> |`
- a word
    - one or more characters separated by unquoted whitespace (space, tab, newline)
    - a pair of quotes and what's inside them

already in the tokenization phase we need to consider quotes: if we are inside quotes, don't treat operators or whitespace differently to other characters

### examples of dividing into tokens

- `echo hello > file` --> echo, hello, >, file
    - command echo
    - arguments hello
    - outfile file
- `echo hello >file` --> echo, hello, >, file
- `echo hello>file` --> echo, hello, >, file
- `export name=value` --> export, name=value
    - command export
    - arguments name=value
	- `echo $a$b` --> echo, \$a$b
    - command echo
    - arguments onetwo
- `echo hi ""` --> echo, hi, ""
    - command echo
    - arguments hi
- `echo hi""` --> echo, hi""
- `echo "  hi "` --> echo, "  hi "
- `echo "a  b  c"` -->, echo, "a  b  c"
- `echo hi | rev <file` --> echo, hi, |, rev, <, file
    - command echo
    - arguments hi
    - pipe
    - command rev
    - infile file
- `cat a b c | rev`
    - command cat
    - arguments a b c
    - pipe
    - command rev

## then what

(heredoc)

- The point of the whole thing is to run commands, give the commands things as input and direct the output to where we want it to go
- every command can have arguments, infiles and/or outfiles associated with them, and we need to do this "chunking together"
- in minishell, the commands are separated by pipes
    - there can only be one command per pipe, but there can be pipes without commands
- we shouldn't give all the infiles to execution even if we know we won't use it, since we need to give the error message for a missing infile (if it is missing)


## quotes

we don't need to handle unclosed quotes like in bash, but can instead for example give error

- when we get to a single or double quote, process quotes of the other type than this one, whitespace and operators as characters with no special meaning, until we reach the quote of the matching type


- `'a"b"c'` --> `a"b"c` 
- `"a'b'c"` --> `a'b'c`
- `$USER` --> `ssuopea`
- `'$USER'` --> `$USER`
- `"$USER"` --> `ssuopea`
- `""a""` --> `a` ("" a "")
- `"""a"""` --> `a` ("" "a" "")
- `'''a'''` --> `a`
- `"   hi"` --> `   hi`
- `'''a'b'c'` --> `abc` ('' 'a' b 'c')
- `""'a'b"c"` --> `abc`
- `""'""` unclosed quote
- `"'"` --> `'`
- `'""'` --> `""`
- `"''"` --> `''`
- `a""""b` --> `ab`

- koan: what do you need to give echo, using only characters `'` and `"` to output `'""'`?



## $ expansions

- after a dollar sign, if the next one is `?`, expand to the error code, otherwise continue until the next whitespace, operator or quote and then look it up
- if there is no variable with such name, expand to nothing

- after a `$`, go char by char, and every character check if theres a match in the environment (or `$?`)  <-- this doesn't work, because `$USERasd$PWD` shouldn't expand
- in a heredoc don't do a substitution if the delimiter contains quotes (single or double)
    - when closing the heredoc, the closing delimiter must be how the opening delimiter looks like after removing quotes, so `<<eof""` will only be closed by `eof` (not closed by `eof""`), `<<eof'"'` will be closed only by `eof"` (since quotes have no special meaning inside an heredoc with quotes in the opening delimiter)

```bash
> export a="  a  b  c  "
> echo $a
a b c
> echo "$a"
  a  b  c  
> cat <<doc
> $a
> doc
  a  b  c  
```
this is because in the `echo $a` case a, b and c become three arguments, whereas `echo "$a"` is one argument. This means that we need to expand before creating the argument vector

but why:
```bash
> export a="  a  b  c  "
> export b="a  b  c  "
> echo x$a
x a b c
> echo x$b
xa b c
```

- how is the heredoc stored?
- expansions result in regular strings with no special meanings
- 

# heredoc

- for every line of input inside heredoc, (if there's no quotes in the delimiter) first check for delimiter and if there is none, expand
- heredoc gets stored as a file in temp

## interesting cases

- only an outfile `>file` without a command will create a file 
- only an infile `<file`
- only `<in >out` will create out but it will be empty
- only multiple oufiles `>file1 >file2` will create all the files and they will be empty
- only a command
- nothing
- one command with arguments `echo hello`
- a command with arguments pipes to a command without arguments `echo hello | rev`
- a command with arguments pipes to a command with arguments `ls -l | grep something`
- `cat a | rev < b`
- `cat a >b | rev` outputs nothing to stdout, only in the file b
- `cat <<one >file | rev <<two`
- `<a | rev` does nothing
- `cat a b >x c` will put contents of abc into x, so the order doesn't matter



# from the bash reference manual


## order of operation

1. Read input from a file, or from a string with -c, or from the user's terminal
2. Breaks the input into words and operators (tokenization)
3. Parse tokens into *simple* and *compound* commands (??)
4. Expand, turn the expanded things into lists of filenames, and commands and arguments
5. Do redirections and remove redirection operations from the argument list
6. Executes the command
7. Optionally waits for the command to complete and collects its exit status

## expansion

### the seven kinds of expansion

1. braces `{}` (we don't do this)
2. tilde `~` (we don't do this, I think?)
3. parameter and variable `$` (we don't do parameter expansion I think?)
4. command substitution `$` (we don't do this)
5. arithmetic `$` (we don't do)
6. word splitting (after expansion there might be more words than before)
7. filename `* ? [` (we don't do)

After the expansions, all unquoted `\ ' "` that didn't result from the expansions are removed

# parameters / variables

- "a **variable** is a *parameter* denoted by a *name*"
- to give the value `value` to variable called `name`, run `export name=value`
- if a value is not given, the value will be "the null string"
- the quotes get removed from the value

# redirections

The infile is opened, stdin is closed, and then the fd of infile is duplicated, and since dup uses the smallest available fd and 0 (stdin) is free, it will use that. Now a program uses the infile instead of standard in
