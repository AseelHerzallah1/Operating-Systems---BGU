#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    printf("before allocation: %d\n", memsize());
    char *mem = (char *) malloc(sizeof(char) * 20000);
    printf("after allocation: %d\n", memsize());
    free(mem);
    printf("after realese: %d\n", memsize());
    exit(0, "");
}