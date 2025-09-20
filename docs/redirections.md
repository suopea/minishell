
# redirections

## standard error, standard out

Both stderr and stdout get printed on the terminal, but when redirecting, `>` will take only stdout to the file and print stderr and `2>` will take only stderr to the file and print stdout.

## input redirection `<`

- `cat file | tr 'e' 'X'` is the same as `tr 'e' 'X' < file`
- `tr 'e' 'X' < ./a.out` doesn't make sense since it reads the program file instead of running it
- `echo < out` does nothing, `cat < out` is the same as `cat out`

## heredoc `<<`

Kinda like `<`, but it will be like a file. It will keep taking input until the first word comes again. It's not exactly like a file, because it will substitute varibles, so anything that starts with a `$` will become something else. The first word after the `<<` is called a *delimiter*.

```bash
cat << delimiter
one
two
three
delimiter
```
If the delimiter is in single or double quotes, there's no expansion.

`<<-` is like `<<`, but it will remove tabs. We don't need to implement this.

We can send the output using heredoc like this:

```bash
cat << delimiter > file
one
two
three
delimiter
```

we can also pipe with heredoc:

```bash
cat << delimiter | command
one
two
three
delimiter
```

and we can even output that to a file

```bash
cat << delimiter | command > file
one
two
three
delimiter
```

# edge cases

- `cat file.txt >> file.txt` is not allowed
- `cat file.txt > file.txt` is allowed?? but will empty the file
- `command > file1 > file2` will only output to `file2`, but will create/truncate all the ones before it
- `&` is part of bash but we don't need to implement it, but we should think how we react to it


