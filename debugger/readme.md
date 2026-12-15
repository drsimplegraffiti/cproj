### GDB Debugger

```bash
gcc -Wall -Wextra -Wpedantic -g3 -Og main.c -o main
gdb ./main
```

```md
## Inside GDB

| Command            | Purpose                          |
| ------------------ | -------------------------------- |
| `break main`       | Set breakpoint at main           |
| `run`              | Start program                    |
| `next`             | Execute next source line         |
| `step`             | Enter a function                 |
| `finish`           | Finish current function          |
| `continue`         | Continue execution               |
| `backtrace`        | Show function call stack         |
| `frame 1`          | Select stack frame               |
| `info locals`      | Show local variables             |
| `info args`        | Show function arguments          |
| `print variable`   | Inspect a variable               |
| `display variable` | Automatically display a variable |
| `watch variable`   | Stop when variable changes       |
| `x/16xb address`   | Examine 16 bytes of memory       |
| `disassemble`      | Show machine instructions        |
| `info registers`   | Show CPU registers               |
```

### TUI

```bash
gdb -tui ./main #or tui enable

layout src
layout asm
layout split
layout regs
```

### strace for systems calls

```bash
strace ./main
strace -e trace=write ./main

ltrace ./main
```

# Use These Tools for Deeper C Inspection

| Tool         | What to investigate                               |
| ------------ | ------------------------------------------------- |
| `ctags`      | Generate symbol tags for source navigation        |
| `cscope`     | Find function definitions, callers and references |
| `gdb`        | Runtime debugging                                 |
| `strace`     | System calls                                      |
| `ltrace`     | Library calls (where supported)                   |
| `objdump`    | Assembly and binary inspection                    |
| `readelf`    | ELF executable structure                          |
| `nm`         | Symbols in object files                           |
| `addr2line`  | Convert addresses to source locations             |
| `xxd`        | Inspect binary data                               |
| `clang-tidy` | Static analysis                                   |
| `cppcheck`   | Static analysis                                   |

# Resources I Would Make Part of Your Daily Reading

1. [Beej's Guide to C Programming](https://beej.us/guide/bgc/) – practical C concepts.
2. [cppreference C reference](https://en.cppreference.com/w/c) – C language and library reference.
3. [GDB documentation](https://sourceware.org/gdb/current/onlinedocs/gdb/) – debugging.
4. [Linux man-pages](https://man7.org/linux/man-pages/) – system calls and library interfaces.
5. [Compiler Explorer](https://godbolt.org/) – compare C source with generated assembly.
6. [clangd design documentation](https://clangd.llvm.org/design/) – understand how a language server works.
