#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct {
    char** data;
    size_t size;
    size_t capacity;
} Cmd;

void init_build(Cmd* c);
int  cmd_append(Cmd* c, const char* cmd);
void free_cmd(Cmd* c);

#ifdef VECTOR_IMPLEMENTATION

#include <string.h>
#include <stdlib.h>

void init_build(Cmd* c)
{
    c->data     = NULL;
    c->size     = 0;
    c->capacity = 0;
}

int cmd_append(Cmd* c, const char* cmd)
{
    if (c->size + 1>= c->capacity) {
        size_t new_cap = (c->capacity == 0) ? 4 : c->capacity * 2;
        char** temp = realloc(c->data, sizeof(char *) * new_cap);

        if (!temp) return -1;

        c->data     = temp;
        c->capacity = new_cap;
    }
    c->data[c->size] = malloc(strlen(cmd) + 1);

    if (!c->data[c->size]) return -1;

    strcpy(c->data[c->size], cmd);
    c->size++;
    
    c->data[c->size] = NULL;
    return 0;
}

void free_cmd(Cmd* c)
{
    for (size_t i = 0; i < c->size; i++) {
        free(c->data[i]);
    }

    free(c->data);
    c->data     = NULL;
    c->size     = 0;
    c->capacity = 0;
}

#endif
#endif
