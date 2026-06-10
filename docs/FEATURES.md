# SpiderShell Feature Guide

## Commands

| Built-in | Purpose |
| --- | --- |
| `cd [dir]` | Change the shell's working directory |
| `pwd` | Print the current directory |
| `history` | Show persistent command history |
| `jobs` | Show active background jobs |
| `theme [name]` | Show or select a Spider-Verse theme |
| `help`, `clear`, `exit` | Shell essentials |
| `spidey`, `webhead`, `multiverse` | Tasteful project extras |

## Syntax

SpiderShell recognizes single and double quotes, backslash escapes, input/output
redirection (`<`, `>`, `>>`), chained pipelines (`|`), and background jobs (`&`).
Use `!!` to repeat the previous command and `!N` to run history entry N.

In interactive mode, Up/Down browse history and Tab completes commands or files.

## Configuration

SpiderShell reads `~/.spidershellrc` on startup:

```ini
theme=miles
banner=true
color=true
prompt={icon} {identity}@SpiderShell {cwd} > 
```

Valid themes are `miles`, `classic`, `gwen`, and `2099`. Prompt placeholders are
`{icon}`, `{identity}`, and `{cwd}`.

## Easter Eggs

The themed built-ins contain a few small details for curious users. They never
alter command execution or normal shell behavior.
