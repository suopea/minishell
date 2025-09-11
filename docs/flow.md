# in general

- initialize
    - handle signals
    - initialive environment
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
    - quotes expansion
    - dollar signs expansion
        - `$?`
        - environment variables
    - do something with heredoc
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

## tokenization

a token is:
- an operator `< > << >> |`
- a word
    - one or more characters separated by unquoted whitespace (space, tab, newline)
    - a pair of quotes and what's inside them

### examples

- `echo hello > file` --> echo, hello, >, file
- `echo hello >file` --> echo, hello, >, file
- `echo hello>file` --> echo, hello, >, file
- `export name=value` --> export, name=value
- `echo $a$b` --> echo, $a$b
- `echo hi ""` --> echo, hi, ""
- `echo hi""` --> echo, hi""
- `echo "  hi "` --> echo, "  hi "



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

