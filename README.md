#  MiniShell — Custom Linux Command-Line Shell

> A modular Linux shell implemented from scratch in C which does
> process management, signal handling, inter-process communication,
> command parsing, job control, and Linux system calls.

---

## 📌 Project Overview

MiniShell is a custom command-line shell developed in **C** for a Linux
environment.

The project focuses on understanding how a shell works internally rather
than simply using an existing shell.

MiniShell reads commands from the user, identifies the command type,
creates and manages processes, executes external programs, handles
terminal signals, manages stopped processes, and connects multiple
processes using pipelines.

The implementation is built using **Linux/POSIX system calls and APIs**
such as `fork()`, `execvp()`, `waitpid()`, `pipe()`, `dup()`,
`signal()`, `kill()`, `open()`, and `read()`.

---

## 🚀 Key Features

### 🔹 Command Processing

- Interactive command-line interface
- Command input parsing and validation
- Leading and multiple-space handling
- Pipe (`|`) detection and parsing
- Command classification
- Built-in and external command separation
- Unknown command detection
- Dynamic command argument construction

### 🔹 Process Management

- Process creation using `fork()`
- Program execution using `execvp()`
- Parent-child process synchronization using `waitpid()`
- Child process status tracking
- `WUNTRACED` support for detecting stopped processes
- Separate signal behavior for shell and child processes

### 🔹 Signal Handling

MiniShell handles terminal signals using custom signal handlers.

| Signal | Function |
|--------|----------|
| `SIGINT` | Handles `Ctrl + C` |
| `SIGTSTP` | Handles `Ctrl + Z` |
| `SIGCHLD` | Handles child process state changes |

The shell distinguishes between the shell process and the currently
running child process while handling signals.

---

## ⚙️ Process Execution Architecture

External commands follow the following execution flow:

```text
                    User Command
                         │
                         ▼
                 Input Validation
                         │
                         ▼
                  Extract Command
                         │
                         ▼
                  Command Checking
                         │
              ┌──────────┴──────────┐
              │                     │
          Built-in              External
              │                     │
              ▼                     ▼
        Execute Directly          fork()
                                    │
                              ┌─────┴─────┐
                              │           │
                           Child        Parent
                              │           │
                         execvp()      waitpid()
                              │           │
                              ▼           │
                       Linux Program      │
                              │           │
                              └─────┬─────┘
                                    ▼
                              Return to Shell
