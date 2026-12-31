# my-shell

A minimal Unix shell and coreutils written from scratch in C.

> [!IMPORTANT]
> This code was written by hand, without the use of AI.

## Usage

Requires Linux, `gcc` and `make`.

```sh
make                      # build everything into bin/
./bin/my_shell            # start the shell (Ctrl+D to exit)
./bin/my_cat -n Makefile  # print a file with line numbers
make clean
```

## Roadmap

### Shell

- [x] Run commands with `fork` / `execvp`
- [ ] Builtins: `cd`, `exit`, `pwd`, `export`
- [ ] Redirections: `>`, `>>`, `<`
- [ ] Pipes: `|`
- [ ] Signals: Ctrl+C should not kill the shell
- [ ] Quotes and variables: `"a b"`, `$HOME`, `$?`

### Coreutils and tools

- [x] `cat` (stdin, multiple files, `-n`)
- [ ] `echo`, `wc`
- [ ] `head`, `tail`
- [ ] `cp`, `mv`, `rm`
- [ ] `ls`
- [ ] `grep`
- [ ] `ps`

### Project

- [ ] `tests/`: compare output against the real commands
