#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(2, "ERROR: ussage: pingpong <int>\n");
        exit(1);
    }

    int n = atoi(argv[1]);
    if (n < 1)
    {
        fprintf(2, "ERROR: the number of rounds must be greater than "
                "or equal to 1\n");
        exit(1);
    }

    // open a semaphore for 'ping' and open a semaphore for 'pong'
    if (sem_open(0, 1) == 0 || sem_open(1, 0) == 0)
    {
        fprintf(2, "ERROR: sem_open error\n");
        exit(1);
    }

    printf("ping\n");
    exit(0);
}

