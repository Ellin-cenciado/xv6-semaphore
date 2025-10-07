#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXSEM 128

static int
get_sem(int value)
{
    if (value < 0)
        return -1;

    int id = 0;
    while (id < MAXSEM && (sem_open(id, value) == 0))
        id++;

    if (id == MAXSEM)
        return -1;

    return id;
}

static void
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

static void
free_sem(int sem)
{
    if (sem >= 0)
    {
        if (sem_close(sem) == 0)
        {
            fprintf(2, "ERROR: sem_close failed\n");
            exit(1);
        }
    }
}

void
pingpong(int rounds)
{
    int ping_sem = get_sem(1);
    int pong_sem = get_sem(0);

    if (ping_sem < 0 || pong_sem < 0)
    {
        fprintf(2, "ERROR: there are no available sem slots\n");
        goto err;
    }

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "ERROR: fork failed\n");
        goto err;
    }

    if (pid == 0)
    {
        play_rounds(ping_sem, pong_sem, "ping", rounds);
        exit(0);
    }
    else
    {
        play_rounds(pong_sem, ping_sem, "      pong", rounds);
        wait(0);
    }

    free_sem(ping_sem);
    free_sem(pong_sem);
    return;

err:
    free_sem(ping_sem);
    free_sem(pong_sem);
    exit(1);
}

int
main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(2, "ERROR: usage: pingpong <int>\n");
        exit(1);
    }

    int N = atoi(argv[1]);
    if (N < 1)
    {
        fprintf(2, "ERROR: the number of rounds must be greater than "
                "or equal to 1\n");
        exit(1);
    }

    pingpong(N);
    exit(0);
}

