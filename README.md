# Microshell

A simple Linux shell written in C, developed as part of an Operating Systems course project.

## Features

### Core (Mandatory)
- **Command Prompt:** Displays the current working directory in the `[{path}] $` format.
- **Built-in Commands:**
  - `cd` – changes the current working directory (behaves like Bash `cd`, including `cd`, `cd ~`, `cd -`, `cd ..`).
  - `exit` – cleanly terminates the shell.
  - `help` – displays information about the author and available shell features.
- **External Program Execution:** Runs programs and scripts located in directories specified by the `PATH` environment variable, supporting command-line arguments (implemented using `fork()` and `execvp()`).
- **Error Handling:** Prints clear error messages when a command cannot be interpreted or a system call fails.

### Custom Command Implementations
*To be completed.*

### Additional Features (Planned / Implemented)
- [ ] Displaying the currently logged-in username in the prompt
- [ ] Colored prompt / output (ANSI escape codes)
- [ ] Support for quoted arguments
- [ ] Signal handling (e.g., `Ctrl+C`, `Ctrl+Z`)
- [ ] Command history (arrow key navigation)
- [ ] Tab autocompletion

## Project Structure

```text
.
├── microshell.c    # Main source file
├── Makefile        # Build automation file
└── README.md       # Project documentation
