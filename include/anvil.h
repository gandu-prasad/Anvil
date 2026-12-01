#ifndef ANVIL_H
#define ANVIL_H

#include <stddef.h>

typedef struct {
    char** data;
    size_t size;
    size_t capacity;
} Cmd;

void init_build      (Cmd* c);
int  cmd_append      (Cmd* c, const char* cmd);
int  cmd_append_many (Cmd* c, const char* const* strs,size_t n);
void free_cmd        (Cmd* c);
void commands        (Cmd* c);
int  make            (Cmd* c);
int  run             (Cmd* c);
int  cflags          (Cmd* c, const char* const* strs, size_t n);

// command vector implementation first

//#ifdef ANVIL_IMPLEMENTATION

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#define ARRAY_LEN(arr) (sizeof(arr) / sizeof(arr[0]))

void init_build (Cmd* c)
{
    c->data = NULL;
    c->size = 0;
    c->capacity = 0;
}

static int cmd_reserve(Cmd* c, size_t need)
{
    if (need <= c->capacity) return 0;

    size_t new_cap = c->capacity ? c->capacity : 4;

    while (new_cap < need) new_cap *= 2;

    char** temp = realloc(c->data, new_cap * sizeof *temp);

    if (!temp) return -1;

    c->data = temp;
    c->capacity = new_cap;

    return 0;
}


int cmd_append (Cmd* c, const char* cmd)
{
    if (cmd_reserve(c, c->size + 1) != 0) return -1;

    char* copy = strdup(cmd);

    if (!copy) return -1;

    c->data[c->size++] = copy;
    return 0;
}

int cmd_append_many(Cmd* c, const char* const* cmds, size_t n)
{
    if (cmd_reserve(c, c->size + n) != 0) return -1;

    for (size_t i = 0; i < n; i++) {
        if (cmd_append(c, cmds[i]) != 0) return -1;
    }

    return 0;
}

void free_cmd (Cmd* c)
{
    for (size_t i = 0; i < c->size; i++) {
        free(c->data[i]);
    }

    free(c->data);
    c->size = 0;
    c->capacity = 0;
    init_build(c);
}

void commands(Cmd* c)
{
    printf("[ INFO ] : ");
    printf("Compilation Successfull\n");

    printf("[ COMMANDS RAN ] : ");

    for (size_t i = 0; i < c->size; i++) {
        printf("%s ", c->data[i]);
    }
    printf("\n[ EXECUTION ]\n");
}

int cflags(Cmd* c, const char *const *strs, size_t n)
{
    
}

#ifdef _WIN32

#include <windows.h>

// process 

#else

#include <unistd.h>
#include <unistd.h>
#include <sys/wait.h>

int make(Cmd* c)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("failed to fork the process");
        return 1;
    }

    if (pid == 0) {
        execvp(c->data[0], c->data);
        perror("execvp failed to execute the child process");
        _exit(127);
    }
    else {
        int status;
        waitpid(pid, &status, 0);

        if(WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            commands(c);
        } else {
            printf("Compilation Failed\n");
        }
    }
    //free_cmd(c);
    return 0;
}

int run(Cmd* c)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("failed to fork the process");
        return 1;
    }

    if (pid == 0) {
        execvp(c->data[0], c->data);
        perror("execvp failed to execute the child process");
        _exit(127);
    }

    else {
        int status;
        waitpid(pid, &status, 0);
        if(WIFEXITED(status) && WEXITSTATUS(status) != 0) {
         
            printf("Running Failed\n");
        }
    }


}

#endif

#endif

#endif
