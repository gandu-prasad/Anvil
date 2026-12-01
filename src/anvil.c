#define ANVIL_IMPLEMENTATION

#include "../include/anvil.h"

int main()
{
    Cmd c;

    init_build(&c);

    const char* cmd[] = {"gcc", "main.c", "-o", "main"};

    cmd_append_many(&c, cmd, ARRAY_LEN(cmd));

    int sucess = make(&c);
   
    free_cmd(&c);

    if (sucess == 0) 
    {
        cmd_append(&c, "./main");
        int exe = run(&c);
        free_cmd(&c);
    }

    return 0;
}
