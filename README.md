*This project has been created as part of the 42 curriculum by jtoro-ba and pde-told.*

# minishell

## Description

Minishell is a simplified Unix shell written in C, inspired by Bash.
The goal of this project is to understand how a shell works under the hood by implementing core features such as command parsing, process execution, and environment variable management.

This project handles:

* Command execution (built-ins and external binaries)
* Pipes (`|`) and redirections (`>`, `<`, `>>`)
* Environment variables and expansion (`$VAR`)
* Signal handling (Ctrl+C, Ctrl+D, Ctrl+)
* Basic parsing with quote handling

The focus is on low-level system programming concepts such as process creation (`fork`), execution (`execve`), file descriptors, and inter-process communication.

## Instructions

### Requirements

* Unix-based system (Linux or macOS)
* GCC compiler
* Make

### Installation

Clone the repository and compile the project:

```bash
git clone https://github.com/your-username/minishell.git
cd minishell
make
```

### Usage

Run the shell:

```bash
./minishell
```

You can then execute commands as you would in a standard shell:

```bash
ls -la
echo "Hello world"
cat file.txt | grep hello
```

### Built-in Commands

* `echo`
* `cd`
* `pwd`
* `export`
* `unset`
* `env`
* `exit`


## Resources

### Concepts

* Unix process management (fork, execve, wait)
* File descriptors and redirections
* Pipes and inter-process communication
* Signal handling
* Parsing and tokenization

### Documentation

* `man bash`
* `man 2 fork`
* `man 2 execve`
* `man 2 pipe`
* `man 2 dup2`
* `man 7 signal`

### Helpful references

* Bash manual: https://www.gnu.org/software/bash/manual/

---
