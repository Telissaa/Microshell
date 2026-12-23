#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 64

typedef struct {
    bool running;
} ShellState;

static int parse_line(char *line, char **args, int max_args)
{
    int argc = 0;
    char *token = strtok(line, " \t\r\n");

    while (token != NULL && argc < max_args - 1) {
        args[argc] = token;
        argc++;
        token = strtok(NULL, " \t\r\n");
    }

    args[argc] = NULL;
    return argc;
}

static void sh_print_prompt(void)
{
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("[%s] $ ", cwd);
    } else {
        perror("getcwd");
        printf("[?] $ ");
    }
    fflush(stdout);
}

static void sh_exec_external(char **args)
{
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        // Child process
        execvp(args[0], args);
        perror(args[0]);
        _exit(EXIT_FAILURE); // kills child process in linux kernels
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

int main(void)
{
    ShellState state = {.running = true};
    char *line = NULL;
    size_t cap = 0;

    while (state.running) {
        sh_print_prompt();
        char *args[MAX_ARGS];

        ssize_t len = getline(&line, &cap, stdin);
        if (len == -1) {
            printf("\n");
            break;
        }
        int argc = parse_line(line, args, MAX_ARGS);
        if (argc == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            state.running = false;
            continue;
        }
        sh_exec_external(args);
    }

    free(line);
    return 0;
}
