# allowed fun fun function

## char* readline (const char *prompt);
readline reads a line from the terminal and return it, using prompt as a prompt.  If prompt is NULL or the empty string, readline does not issue a prompt.  The line returned is allocated with malloc(3); the caller ***must free it when finished***.  The line returned has the final newline removed, so only the text of the  line remains.

readline ***returns the text of the line read***.  A blank line returns the empty string.  If EOF is encountered while reading a line, and the line is empty, readline returns NULL.  If an EOF is read with a non-empty line, it is treated as a newline.

## int access(const char *pathname, int mode);
pathname: This argument specifies the path to the file or directory you want to check.

mode: This argument specifies the type of access to check for. It can include one or more of the following flags:<br>
**F_OK** flag: Used to check for the existence of a file.<br>
**R_OK** flag: Used to check for read permission bit.<br>
**W_OK** flag: Used to check for write permission bit.<br>
X_**OK flag: Used to check for execute permission bit.<br>

Return Value:<br>
 The 'access' function returns `0`  if the file has the requested access permissions.<br>
It returns `-1` if the file does not have the requested permissions or if the file does not exist. In such cases, the global variable 'errno' is set to indicate the error.

## void add_history (char *string);

[GNU History Library](https://docs.rtems.org/releases/4.5.1-pre3/toolsdoc/gdb-5.0-docs/pdf/history.pdf)

Place string at the end of the history list. The associated data field (if any) is set to NULL.

```c
char *line = readline("$ ");
if (line && *line) {
    add_history(line);
}
```

##  void rl_clear_history(void);
The function clears the entire history list maintained by the readline library.
```c
// Clear all command history
rl_clear_history();

// After this, up/down arrows won't recall any previous commands
```

## int rl_on_new_line(void);
Tell the update functions that we have moved onto a new (empty) line, usually after outputting a newline.

Returns `0` on success

```c
printf("Command executed successfully\n");
rl_on_new_line();  // Tell readline we're on a new line
rl_redisplay();    // Redraw the prompt and input
```

## int rl_redisplay(void);

Change what's displayed on the screen to reflect the current contents of rl_line_buffer.

## void rl_replace_line (const char *text, int clear_undo);
Replace the contents of rl_line_buffer with text. This preserves the point and mark, if possible. If clear_undo is non-zero, this clears the undo list associated with the current line.


## int chdir(const char *path);

chdir() changes the current working directory of the calling process to the directory specified in path.

Returns `0` on success
Returns `-1` on error and sets `errno` to indicate the error

 `EACCES`: Search permission denied for one of the directories in `path`<br>
 `ENOENT`: The directory specified by `path` does not exist<br>
 `ENOTDIR`: A component of `path` is not a directory<br>

## int open(const char *path, int flags, ... /* mode_t mode */ );

Returns a non-negative file descriptor on success<br>
Returns `-1` on error and sets `errno` <br>

`O_RDONLY`: Open for reading only<br>
`O_WRONLY`: Open for writing only <br> 
`O_RDWR`: Open for reading and writing<br>
`O_CREAT`: Create file if it doesn't exist<br>
`O_TRUNC`: Truncate file to zero length if it exists<br>
`O_APPEND`: Write data at end of file<br>


## int close(int fd);
Closes a file descriptor, so that it no longer refers to any file and may be reused.<br>
`fd`: The file descriptor to be closed. Must be a valid, open file descriptor.<br>
Returns `0` on success<br>
Returns `-1` on error and sets `errno` to indicate the error<br>

```c
// Open file for reading
int fd = open("file.txt", O_RDONLY);
if (fd == -1) {
    perror("open");
    return -1;
}
```
## int pipe(int pipefd[2]);
pipe() creates a pipe, a unidirectional data channel that can be used for interprocess communication. 
`pipefd`: Array of two integers to store the file descriptors<br>
`pipefd[0]`: Read end of the pipe<br>
`pipefd[1]`: Write end of the pipe<br>

success: `0`
error: `-1` and sets `errno`


## pid_t fork(void);
fork() creates a new process by duplicating the calling process.<br>
The new process is referred to as the child process.  The calling process is referred to as the parent process.<br>
The child process and the parent process run in separate memory spaces.<br>

```c
pid_t pid = fork();

if (pid == 0) {
    // Child process
    char *args[] = {"ls", "-l", NULL};
    char *env[] = {"PATH=/bin:/usr/bin", NULL};
    
    if (execve("/bin/ls", args, env) == -1) {
        perror("execve failed");
        exit(1);
    }
    // This line never reached if execve succeeds
} else if (pid > 0) {
    // Parent process
    int status;
    waitpid(pid, &status, 0);
    printf("Child finished\n");
}
```

## pid_t waitpid(pid_t pid, int *wstatus, int options);

waitpid — wait for a child process to stop or terminate



## int dup(int oldfd);
Creates a duplicate of the file descriptor `oldfd`, using the lowest-numbered unused file descriptor.

##  int dup2(int oldfd, int newfd);
The dup2() system call performs the same task as dup(), but instead of using the lowest-numbered unused file descriptor, it uses the file descriptor number specified in newfd.  In other words, the file descriptor newfd is adjusted so that it now refers to the same open file description as oldfd.
```c
if (dup2(px->infile, 0) == -1 || dup2(px->pipefd[1], 1) == -1)
    error_exit("Dup2 failed", px, 1);
```


## int execve(const char *path, char *const _Nullable argv[], char *const _Nullable envp[]);
`path`: The pathname of the executable file to run
`argv`: Array of argument strings passed to the new program. `argv[0]` should be the program name. The array must be terminated by a NULL pointer.
`envp`: Array of environment strings in the format "KEY=value". The array must be terminated by a NULL pointer.

```c
pid_t pid = fork();

if (pid == 0) {
    // Child process
    char *args[] = {"ls", "-l", NULL};
    char *env[] = {"PATH=/bin:/usr/bin", NULL};
    
    if (execve("/bin/ls", args, env) == -1) {
        perror("execve failed");
        exit(1);
    }
    // This line never reached if execve succeeds
} else if (pid > 0) {
    // Parent process
    int status;
    waitpid(pid, &status, 0);
    printf("Child finished\n");
}
```


## exit

## int * __errno_location(void); ?
Returns a pointer to the `errno` variable for the current thread.

The `errno` macro is usually defined as `(*__errno_location())`
This function ensures each thread has its own `errno` value
Automatically called when you use `errno` in your code

```c
#define errno (*__errno_location())
```

## char *getcwd(char *buf, size_t size);
Gets the current working directory path and stores it in a buffer.

`buf`: Buffer to store the current working directory path. If NULL, the function allocates a buffer using `malloc()`.
`size`: Size of the buffer. If `buf` is NULL, this parameter is ignored.

If success, getcwd() return the buf argument.<br>
Otherwise, getcwd() shall return a null pointer and set errno to indicate the error.<br>


## fprintf 

## free



## __GNU_EH_FRAME_HDR ?

## __libc_start_main ?

## malloc



## perror



## printf





## signal

## unlink

