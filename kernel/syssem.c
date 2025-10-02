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
    int in_use; // (in_use = 0) means free, (in_use = 1) means in use
    struct spinlock lock;
} sem;

sem sem_arr[MAXSEM];

void
seminit(void)
{
    for (int id = 0; id < MAXSEM; id++)
    {
        sem_arr[id].value = 0;
        sem_arr[id].in_use = 0;
        initlock(&sem_arr[id].lock, "sem");
    }
}

uint64
sys_sem_open(void)
{
    int id, value;
    argint(0, &id);
    argint(1, &value);

    if (id < 0 || id >= MAXSEM || value < 0)
        return 0;
   
    acquire(&sem_arr[id].lock);

    if (sem_arr[id].in_use == 1)
    {
        release(&sem_arr[id].lock);
        return 0;
    }

    sem_arr[id].value = value;
    sem_arr[id].in_use = 1;
    printf("sem id: %d - sem value: %d\n", id, sem_arr[id].value);

    release(&sem_arr[id].lock);

    return 1;
}

uint64
sys_sem_close(void)
{
    
    int id;
    argint(0,&id);
    if (id < 0 || id >= MAXSEM || sem_arr[id].in_use <= 0) //If it is already closed, return error
    {
        return 0;
    }
    sem_arr[id].in_use = 0;
    
    return 1;
}

uint64
sys_sem_up(void)
{
    int id;
    if (id < 0 || id >= MAXSEM) //If it is already closed, return error
    {
        return 0;
    }
    sem_arr[id].value ++;
    if(sem_arr[id].value == 0){
        wakeup(&sem_arr[id]);
    }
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


