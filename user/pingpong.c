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

void
play_rounds(int my_turn, int next_turn, const char * message, int rounds)
{
    for (int i = 0; i < rounds; ++i)
    {
        if (sem_down(my_turn) == 0)
        {
            fprintf(2, "ERROR: sem_down failed\n");
            exit(1);
        }

        printf("%s\n", message);

        if (sem_up(next_turn) == 0)
        {
            fprintf(2, "ERROR: sem_up failed\n");
            exit(1);
        }
    }
}

int
main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(2, "ERROR: ussage: pingpong <int>\n");
        exit(1);
    }

    int N = atoi(argv[1]);
    if (N < 1)
    {
        fprintf(2, "ERROR: the number of rounds must be greater than "
                "or equal to 1\n");
        exit(1);
    }

    // open semaphores
    int ping_sem = get_sem(1);
    int pong_sem = get_sem(0);

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "ERROR: fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        for (int i = 0; i < N; ++i)
        {
            if (sem_down(ping_sem) == 0)
            {
                fprintf(2, "ERROR: sem_down failed\n");
                exit(1);
            }

            printf("ping\n");

            if (sem_up(pong_sem) == 0)
            {
                fprintf(2, "ERROR: sem_up failed\n");
                exit(1);
            }
        }

        exit(0);
    }
    else
    {
        for (int i = 0; i < N; ++i)
        {
            if (sem_down(pong_sem) == 0)
            {
                fprintf(2, "ERROR: sem_down failed\n");
                exit(1);
            }

            printf("      pong\n");

            if (sem_up(ping_sem) == 0)
            {
                fprintf(2, "ERROR: sem_up failed\n");
                exit(1);
            }
        }

        wait(0);
    }

    if ((sem_close(ping_sem) == 0) || (sem_close(pong_sem) == 0))
    {
        fprintf(2, "ERROR: sem_close failed\n");
        exit(1);
    }

    exit(0);
}

