
- `<out <file >one >two`, so there doesn't need to be any commands, this will create the files one and two
- `echo -nnnnn hi -nnnnn`, the later -nnn will be treated as text and not as a flag
- we should be prepared to hande an empty environment
- `echo '$'$'$` vs `echo 'a'a'a'`

# johnny

- multiple heredocs on one line `cat << h << h`
- trying to expand a missing variable, trying to write to a missing variable `echo hello >> $not_there`
- `'"'"`  is unclosed
- `'"$USER"'` `"'$USER'"`
- `mkdir 1/2/3 && cd 1/2/3 && rm ../../1`
- `env -i ./minishell` empties the environment
- `export a b c d e`
- `export a=`
- `export a=''`
- `echo hello "" something`
- redirection with nothing
- `> file`
- `export ARG='o hello'` `ech$ARG`

```bash
cat << eof
$USER
'$USER'
"$USER"
eof
```

```bash
cat << "eof"
$USER
'$USER'
"$USER"
eof
```

"bash does one level of quote removal per token"

```bash
export = abc
export += dfe
```

- export shows empty variables, env doesn't, export is sorted env is not
- `unset a b c d`
- env variable can't start with a number, can start with letter or underscore, anyways figure out which characters are allowed
- `cat | cat | ls` waits for two cats to take input (the pipes get closed from right to left) study SIGPIPE, this case might look like it leaks
- `cat | echo hello | ls`
- `cd ""test` `cd "" test`
- `>|` or other two operators next to each other should be a syntax error


`tests.sh | ./minishell` works if you use readline instead of get next line?

- `exit abc abc`, `exit 1 abc`, `exit abc 1`, check exit codes
- `^C`, `echo &?`
- the different error codes for all different weird stuff
    - `./minishell/`
    - `./src`
    - `arstsrtsratsr`
- `echo hello""''world`
- `echo hello"''"''world` (only one level get removed) 
- `echo $USER$HOME`, `echo $USER$NOT_THERE` `echo $USERa$NOT_THEREa`
- `unset PWD`
- `unset PATH`
- `sleep 1 | sleep 2 | sleep 3` should take 3 sec
- `sleep 1 | arstarstra | sleep 1` error code is 0, the error code is the rightmost process, not the one that finishes last
- `echo -nnnN hello`
- `echo - hello`
- always check for open file descriptors
- ctrl + D in middle of heredoc complains but doesn't give an error code
- `../../bin/ls`


# boris

- more than 16x `<< EOF` in a row, vs first just `echo` then `<< EOF`

"quote expansion happens at the late stage"
"make sure it doesn't crash or leak, then differences to bash can be argued"

- `export DOG="aaaaa       bbbbbb"`
- `export DOG="       echo       aaaaa"`

- `exit hello`, `exit 5 5` exit is 1 only if it was 0 earlier (don't need to implement this)
- `mkdir -p 1/2/3`, go to innermost dir, remove 2, you can still go .. (`1/2/3/..`) and then ..
    - chdir() does this for you but make sure it doesn't crash or leak
- `echo $`


when tokenizing, the rules are different depending on if you are inside quotes or not

# yutong

- `cat <file|grep NAME`
- `cat "<file"` 
- `echo hello >file1 <file2 >file3


ask johannes
