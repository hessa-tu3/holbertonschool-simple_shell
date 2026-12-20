# C - Simple Shell

`hsh` is a simple UNIX command interpreter written in C as part of the
Holberton School curriculum. It reads commands from the standard input,
finds the matching program, runs it in a child process, and waits for it to
finish. Its output and error messages follow `/bin/sh`.

## Features

- Interactive mode (prompt `($) `) and non-interactive mode (pipes, files)
- Runs commands with arguments, for example `ls -l /tmp`
- Runs commands by full path (`/bin/ls`) or by name, searching the
  directories listed in the `PATH` environment variable
- Passes the current environment to the programs it runs
- Built-in `exit`
- Built-in `env`, which prints the current environment
- Handles end-of-file (`Ctrl+D`)
- Prints errors in the `sh` format, using `argv[0]` as the program name:
  `./hsh: 1: qwerty: not found`

## Requirements

- Ubuntu 20.04 LTS
- `gcc`

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

### Interactive mode

```text
$ ./hsh
($) /bin/ls
hsh main.c shell.c
($) ls -l
total 24
...
($) exit
$
```

### Non-interactive mode

```text
$ echo "/bin/ls" | ./hsh
hsh main.c shell.c
$ cat commands.txt | ./hsh
```

### Error output

```text
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## How it works

1. Print the prompt, only when the input comes from a terminal (`isatty`).
2. Read a line with `getline`. At end-of-file, stop.
3. Split the line into words.
4. If the command is not a path, look for it in each directory of `PATH`.
5. Create a child process with `fork`.
6. In the child, run the program with `execve`, passing the environment.
7. In the parent, wait for the child with `wait`, then go back to step 1.

## Files

| File | Description |
| --- | --- |
| `main.h` | Header file: prototypes, includes, and the `environ` declaration |
| `main.c` | Entry point and main loop |
| `README.md` | This file |

> Add every source file of the project here, with a one-line description.

## Coding standards

- Compiled with `-Wall -Werror -Wextra -pedantic -std=gnu89`
- Betty style, checked with `betty-style.pl` and `betty-doc.pl`
- No more than 5 functions per file
- Include-guarded header files
- No memory leaks
- Only the allowed functions and system calls from the project brief

## Authors

- Hessa Alturiqi
- Maryam
