# Architecture

SpiderShell keeps parsing, process execution, interactive input, configuration,
history, and job lifecycle management in separate modules.

```text
LineEditor -> Shell -> Parser -> Pipeline/Command model
                 |-> POSIX executor (fork, pipe, dup2, execvp, waitpid)
                 |-> Built-ins
                 |-> History / Config / JobManager
```

The parent process handles stateful standalone built-ins. Commands in pipelines
or with redirection execute in children, using file descriptors wired before
`execvp()`. Background pipelines are registered with `JobManager`, which reaps
completed child processes with non-blocking `waitpid()`.
