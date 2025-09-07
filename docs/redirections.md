
# redirections

## standard error, standard out

Both stderr and stdout get printed on the terminal, but when redirecting, `>` will take only stdout to the file and print stderr and `2>` will take only stderr to the file and print stdout.

## input redirection `<`

- `cat file | tr 'e' 'X'` is the same as `tr 'e' 'X' < file`
- `tr 'e' 'X' < ./a.out` doesn't make sense since it reads the program file instead of running it
- `echo < out` does nothing, `cat < out` is the same as `cat out`



# edge cases

- `cat file.txt >> file.txt` is not allowed
- `cat file.txt > file.txt` is allowed?? but will empty the file
- `command > file1 > file2` will only output to `file2`
- `&` is part of bash but we don't need to implement it, but we should think how we react to it
