`set follow-fork-mode child` in gdb to go to child process


# flow

- the minishell program is the parent that spawns children that turn into commands


the input is
- groups of redirects and argv's possibly separated by pipes
- the order of redirects is significant, but the place of argv (`COMMAND`) in relation to redirect does not matter

- from this point on I think we don't need to reorder, or add or remove elements from the linked list, so turning it double linked at this point could be easy and maybe helpful
- or what if we turn it into an array

## what to build in what order

- can run a single with its arguments without infiles or outfiles
- pipe, multiple commands
- infiles
- outfiles

# pipes

- keep track of max two pipes at a time
- each process needs to know the out of the previous pipe and the in of the next one
- once the childs before and after a pipe are connected to the pipe, the parent can forget about it
- right before creating a pipe, the parent knows about about only one fd, the out of the previous pipe
- when forking, there must be at least three file descriptors open (not counting redirects), out of previous pipe and both ends of the newest one
    - parent needs to close previous pipe and in of the newest one
    - child needs to close stdin and stdout
- there's always something before the first pipe, something after the last one and something between every pipe
- even when there's no command in a segment, the redirections get applied and stuff gets moved onward to the next pipe
- pipes must be applied before execve
- we can't create pipes in the child, because then there's no way to tell the parent how to reach that pipe and give it to the next process
- the executed command connected to a pipe in its stdin will wait for input from a pipe when it reaches a `read()` and same for `write()` and stdout
- every segment gets its own child process
- we need to be able to identify and refer to segments
- I don't see why we wouldn't do the dup in the child
- we could have two pairs of pipe fd's



first one
- not counting error, 2 fd's open
- create new_pipe (4 file descriptors now)
- fork (4 in parent, 4 in child)
    - dup2 stdout/new pipe 1 (dup closes stdout) and close new_pipe_1 (2 in child)
    - exec
- new pipe becomes old (still 4)
- make new new pipe (6)
- close old pipe 1 (5)

middle ones
- 5 fd's open in parent
- fork (5 in parent, 5 in child)
    - close new pipe 0 (4, stdin, stdout, new pipe 1, old pipe 0)
    - dup2 stdout/new pipe 1 (dup closes stdout) and close new_pipe_1 (2 in child)
    - dup2 stdin/old pipe 0 (dup closes stdin) and close old pipe 0 (2 in child)
- close old pipe 0 (4)
- new pipe becomes old (still 4)
- close old pipe 1 (3)
- new pipe (5)

last one
- 5 fd's open in parent
- fork (5 in parent, 5 in child)
    - close new pipe 0 (4, stdin, stdout, new pipe 1, old pipe 0)
    - close new pipe 1
    - dup2 stdin/new pipe 0 (dup closes stdin) and close old pipe 0 (2 in child)
- close old pipe 0 (4)
- new pipe becomes old (still 4)
- close old pipe 1 (3)
- new pipe (5)
- close new pipe 0 and 1, close old 0


- wait for the first process to finish instead of the first one to start, to avoid zombie process (the process has ended but the parent thinks it's still alive)
- also you need to catch the exit code of the last (rightmost) process



feels kinda hard to understand what happens when you create a pipe and then fork, it seems like it just magically works
- file descriptors get duplicated, but not the actual files, so in a similar way, when forking, there are twice the phone numbers to pipes, but the same amount of pipes themselves



- after using dup2, there are two phone numbers to the same file, and the old one must be manually closed

- the pipe fds must be closed
- infiles and out files must be closed


If all file descriptors referring to the write end of a pipe have been closed, then an attempt to read(2) from the pipe will see end-of-file (read(2) will return 0).

If all file descriptors referring to the read end of a pipe have been closed, then a write(2) will cause a SIGPIPE signal to be generated for the calling process.  If the calling process is ignoring this signal, then write(2) fails with the error EPIPE.

An application that uses pipe(2) and fork(2) should use suitable close(2) calls to close unnecessary duplicate file descriptors; this ensures that end-of-file and SIGPIPE/EPIPE are delivered when appropriate.

SIGPIPE: broken pipe, write to pipe with no readers

 
# redirections 

- with multiple infiles, only the last one is connected, but all of them are checked for existence. same with oufiles
- infile will replace standard in, outfile will replace standard out


- `>one >two <not_there` creates one and two
- `>one <not_there >two` creates only one
- `ls >one <not` creates empty one and doesn't show ls output
- `ls >one <not | ls` creates empty one and then displays ls output
- `ls >one <not | ls >two` creates empty one and puts ls output to two
- `cat <not_there <file` only shows error
- `cat <file <not_there` only shows error

so it seems that bash goes one by one from left to right and 
- immediately creates the file for outfiles
- on a missing infile, closes files and exits
- it seems that redirects get applied in the child process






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
