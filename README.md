# Unnamed Shell (`ush`)

An experimental Unix-like shell written in C.

`ush` is a small project for exploring how a command-line shell works: reading input, splitting a command into arguments, handling a few built-in commands, and launching external programs. It is a work in progress, not a replacement for Bash or another full-featured shell.

## Features currently implemented

- Executes external programs through `fork()` and `execvp()`.
- Waits for child processes with `waitpid()`.
- Parses command arguments in-place, using pointers into the input buffer.
- Supports single-quoted and double-quoted argument text in the tokenizer.
- Provides the built-in commands:
  - `cd` — changes the current working directory.
  - `pwd` — prints the shell's current working directory.
  - `exit` — exits the shell.
- Provides a `clear` command through normal external-command execution, when available on the system.
- Handles empty input and end-of-file (Ctrl+D).

## Requirements

- A Unix-like operating system.
- A C compiler such as GCC or Clang.
- GNU Make (or a compatible `make` implementation).

The project uses standard Unix process and directory APIs, including `fork()`, `execvp()`, `waitpid()`, `chdir()`, and `getcwd()`.

## Build

Clone the repository and enter the project directory:

```sh
git clone <repository-url>
cd <repository-directory>
```

Build with:

```sh
make
```

The current Makefile compiles the program into an executable named `ush` and then starts it. If you only want to compile it, remove the `./ush` command from the `ush_compile` recipe in the Makefile.

Run the executable directly:

```sh
./ush
```

Remove the compiled executable:

```sh
make clean
```

## Usage

After starting `ush`, enter a command at the prompt.

Examples:

```text
ush> pwd
ush> ls
ush> echo Hello
ush> echo "Hello World"
ush> cd ..
ush> clear
ush> exit
```

External commands are searched for using the process environment's executable search path, as handled by `execvp()`.

Quoted text is kept together as an argument by the tokenizer. The current parser is intentionally small and is not a complete implementation of POSIX shell quoting or escaping rules.

## Built-in commands

| Command | Purpose |
| --- | --- |
| `cd <directory>` | Change the shell's current working directory. |
| `pwd` | Print the current working directory. |
| `exit` | Leave the shell. |

Commands such as `ls`, `echo`, and `clear` are not implemented internally; they are launched as external programs when available.

## Current limitations

This project is experimental and still under development.

- Pipes (`|`) are not implemented.
- Input and output redirection (`<`, `>`, `>>`) are not implemented.
- Command chaining (`&&`, `||`, `;`) is not implemented.
- Background execution (`&`) is not implemented.
- Signal handling such as custom Ctrl+C behavior is not implemented.
- The tokenizer does not yet implement the complete quoting, escaping, expansion, and parsing behavior of a conventional Unix shell.
- Shell features such as environment-variable expansion, wildcard expansion, command substitution, and shell scripting are not implemented.

## Project structure

```text
.
├── main.c
├── parser.c
├── parser.h
├── exec_logic.c
├── exec_logic.h
├── Makefile
├── CONTRIBUTING.md
└── README.md
```

- `main.c` — input loop and dispatch between built-in and external commands.
- `parser.c` / `parser.h` — command cleanup and argument parsing.
- `exec_logic.c` / `exec_logic.h` — directory changes and external process execution.
- `Makefile` — build and clean targets.
- `CONTRIBUTING.md` — contribution guidelines.

## Contributing

Contributions are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request.

The project prioritizes experimentation, understandable code, and lightweight implementation. Keep changes readable and explain unusual naming or non-obvious logic when contributing.

Feel free to contribute, every code is easy to read as much as possible.
Anyone can contribute regardless of who they are.

## Project status

`ush` is an ongoing learning and experimentation project. Features and behavior may change as development continues.
