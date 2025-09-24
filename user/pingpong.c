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

    printf("ping\n");
    printf("n: %d\n", n);
    printf("sem: %d\n", sem_init());
    exit(0);
}

