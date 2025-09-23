#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    printf("ping\n");
    printf("sem: %d\n", sem_init());
    exit(0);
}

