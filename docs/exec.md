# flow

- the minishell program is the parent that spawns children that turn into commands



- turn getenv output into 
- create a pipe for each pipe 
    - if there's no pipes, don't do pipes
- create a child process for each command
- for each child
    - open files
    - run commands
        - try to find the binary from path
        - give the path, argv and env to execve
        - if execve fails, free everything
    - close files

## what to build in what order

- can run a single with its arguments without infiles or outfiles
- infiles
- outfiles
- pipe, multiple commands


# functions

## pipes

`int pipe(int fildes[2])`

will create a pipe and place its in and out into the int array given as a parameter

- you need to close these file descriptors
- according to `man pipe`, it's good practise to close the read end of the first process and the write end of the last one before doing anything
- returns 0 on success, -1 on fail and sets `errno` while not allocating any file descriptors and not touching the fildes given as parameter

## fork

`pid_t fork(void)`

creates a copy of the current process, an exact copy except:
- has an unique pid
- has its own copy of the parent's file descriptors (and directory streams?), referring to the same files as the parent
- pending signals are not inherited, instead they will be an empty set
- other things that are not probably important now

- both parent (the original) and child (younger) processes are able to execute independently "before either one terminates"
- returns 0 to the child process and the child's pid to the parent, or on fail return -1 to parent and `errno` is set
- both processes continue onwards from the fork function

## execve

`int execve(const char *pathname, char const **argv, char const **envp)`

the process calling execve gets turned into the program in `pathname`
- stack and heap get reset
- pathname must either be a binary or a script starting with a shebang (`#!sh`)
- `argv` is exactly what you'd assume it is
- env is an array of key-value pairs formatted `key=value` and null terminated, very similar to `argv`
- `execve()` doesn't return on success on fail return -1 and set `errno`
- inherits user and group id
- "all process arttributes are preserved" during `execve()`, except:
    - the "dispositions" of signals that are being caught get reset 
    - "alternate signal stacks" are not preserved
    - open directory streams are closed
    - other things that are not probably important now
    - terminatino signal is reset to `SIGCHLD`
- "all threads other than the calling thread are destroyed during `execve()"`??
- "file descriptors remain open across an `execve()`"
- the process being called really is the same as the one calling it, it's the same pid and everything

### example

```c
// file to exec

int main(int argc, char *argv[])
{
    for (int j = 0; j < argc; j++)
        printf("argv[%d]: %s\n", j, argv[j]);

    exit(EXIT_SUCCESS);
}

// the calling file
int main(int argc, char *argv[])
{
    char *newargv[] = { NULL, "hello", "world", NULL };
    char *newenviron[] = { NULL };

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file-to-exec>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    newargv[0] = argv[1];

    execve(argv[1], newargv, newenviron);
    perror("execve");   /* execve() returns only on error */
    exit(EXIT_FAILURE);
}

```

which would be called (after compilation) with

```
> ./calling ./call_me
argv[0]: ./myecho
argv[1]: hello
argv[2]: world

```
