# SpiderShell

**macOS Terminal meets Miles Morales.** SpiderShell is a polished C++17 Unix
shell built directly on POSIX primitives. It is fast, compact, readable, and
designed as a portfolio-quality systems programming project.

![SpiderShell terminal preview](assets/terminal-preview.svg)

## Highlights

- Executes programs with `fork()`, `execvp()`, and `waitpid()`
- Chained pipelines and `<`, `>`, `>>` redirection
- Background jobs with IDs, status display, and zombie prevention
- Persistent history at `~/.spidershell_history`, including `!!` and `!N`
- Interactive Up/Down history navigation and Tab completion
- Correct tokenization of quotes, escapes, operators, and whitespace
- Four restrained Spider-Verse themes configured through `~/.spidershellrc`
- Modular C++17 codebase with parser and integration tests

## Build

Requirements: macOS or Linux, POSIX APIs, GNU Make, and `clang++` or `g++`.

```bash
git clone <your-repository-url>
cd SpiderShell
make
./bin/spidershell
```

Install it for the current user:

```bash
make install
spidershell
```

Make sure `~/.local/bin` is in `PATH`. Remove it with `make uninstall`.

## Quick Tour

```bash
echo "Friendly Neighborhood Spider-Man"
cat input.txt | sort | uniq > output.txt
sleep 10 &
jobs
history
!!
theme gwen
multiverse
```

Run one command without entering interactive mode:

```bash
./bin/spidershell -c 'printf "b\na\n" | sort'
```

## Configuration

Copy a starter theme and customize it:

```bash
cp themes/miles.conf ~/.spidershellrc
```

```ini
theme=miles
banner=true
color=true
prompt={icon} {identity}@SpiderShell {cwd} > 
```

Available themes: `miles`, `classic`, `gwen`, and `2099`.

## Development

```bash
make test
make clean
```

See [docs/FEATURES.md](docs/FEATURES.md) for the complete usage guide and
[docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for implementation details.

## Platform Notes

SpiderShell intentionally targets POSIX systems. It uses only the C++ standard
library and POSIX APIs, with no shell or line-editing dependencies.

## License

This project is provided under the MIT License. Spider-Man names and themes are
used as non-commercial fan inspiration; Marvel characters remain the property
of their respective owners.
