#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXSEM 128

int
get_sem(int value)
{
  if (value < 0)
  {
    fprintf(2, "ERROR: sem value cannot be negative\n");
    exit(1);
  }

  int id = 0;
  while (id < MAXSEM && (sem_open(id, value) == 0))
    id++;

  if (id == MAXSEM)
  {
    fprintf(2, "ERROR: no available sem slots\n");
    exit(1);
  }

  return id;
}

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

    // open semaphores
    if (sem_open(0, 1) == 0 || sem_open(1, 0) == 0)
    {
        fprintf(2, "ERROR: sem_open failed\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "ERROR: fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        for (unsigned int i = 0; i < n; ++i)
        {
            if (sem_down(0) == 0)
            {
                fprintf(2, "ERROR: sem_down failed\n");
                exit(1);
            }

            printf("ping\n");

            if (sem_up(1) == 0)
            {
                fprintf(2, "ERROR: sem_up failed\n");
            }
        }

        exit(0);
    }
    else
    {
        for (unsigned int i = 0; i < n; ++i)
        {
            if (sem_down(1) == 0)
            {
                fprintf(2, "ERROR: sem_down failed\n");
                exit(1);
            }

            printf("      pong\n");

            if (sem_up(0) == 0)
            {
                fprintf(2, "ERROR: sem_up failed\n");
                exit(1);
            }
        }

        wait(0);
    }

    if (sem_close(0) == 0 || sem_close(1) == 0)
    {
        fprintf(2, "ERROR: sem_close failed\n");
        exit(1);
    }

    exit(0);
}

