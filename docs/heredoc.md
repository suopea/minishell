
- start by trying out all of the edgy cases in bash and try to understand them
- you can use `make doc` to test, or `make gdoc` to test in gdb
- edit the test file `tests/heredoc_test.c` and add what you need to test, for example something to show what's inside the files that the heredoc code creates
- you can change the `heredoc()` to have parameters if you want!
- let's do the expansions together, since I've already made code for it

# main flow

Each heredoc should be turned into a file. Later minishell gives the names of the files to execution.

- go through the linked list, looking for tokens whose type is `HEREDOC`
- when you find a heredoc token, go to the function that will handle the heredoc
- create a file for the heredoc
- if there are quotes in the delimiter (delimiter is the word after `<<`) remove them. make sure the program remembers if there was quotes or not
- start a loop asking input from the user
    - check if the input was the delimiter, if it was, exit the loop
    - if you didn't remove quotes from the delimiter, expand the variables
    - write the input into the file
    - start the loop over
- when the user inputs the delimiter, change the `argv[0]` of the token to the filename of the heredoc

I think these should be right? but I'm probably wrong! ask other people

# signals and errors etc

- we need to figure out what happens if the heredoc is interrupted with ctrl-c or ctrl-d, but let's do that later
- in general first let's focus on getting the main thing working and then let's worry about errors and stuff
- in bash there can't be more than 16 heredocs in a row, we can decide what to do about it. Maybe we will just give an error before even running `heredoc()`

# questions / unknowns

- when are the heredoc files deleted? maybe after execution, and in signal handlers and errors?
- should we maybe split the `HEREDOC` type into quoted and unquoted? if that would make your life easier we can do that
- where should the heredoc files go?
- does it matter what the names of the files are?

# edgy cases

- there can be multiple heredocs, for example `cat <<one <<two`. In that case we first only care about the first one, and when the first one is closed with `one`, then we create the file for the `two`. Try it out, see what happens:

```bash
cat <<one <<two
> two
```

- `""eof` is basically the same as `"eof"` or `eof""`, each is quoted, so no expansions, and each will be closed with `eof`, so without quotes
- `"'"eof` will be closed with `'eof`

