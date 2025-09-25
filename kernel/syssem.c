#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

#define MAXSEM 128

typedef struct sem_s {
    int value;
} sem;

sem sem_arr[MAXSEM];

uint64
sys_sem_open(void)
{
    int id, value;
    argint(0, &id);
    argint(1, &value);

    if (id < 0 || id >= MAXSEM || value < 0)
    {
        return 0;
    }
    
    sem_arr[id].value = value;
    printf("sem id: %d - sem value: %d\n", id, sem_arr[id].value);

    return 1;
}

uint64
sys_sem_close(void)
{
    //
    // COMPLETAR
    //
    return 1;
}

uint64
sys_sem_up(void)
{
    //
    // COMPLETAR
    //
    return 1;
}

uint64
sys_sem_down(void)
{
    //
    // COMPLETAR
    //
    return 1;
}


