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
    int in_use;             // 0 = free, 1 = in use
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

    release(&sem_arr[id].lock);

    return 1;
}

uint64
sys_sem_close(void)
{
    int id;
    argint(0,&id);
    
    acquire(&sem_arr[id].lock);
    if (id < 0 || id >= MAXSEM || sem_arr[id].in_use <= 0) //If it is already closed, return error
    {
        release(&sem_arr[id].lock);
        return 0;
    }

    sem_arr[id].in_use = 0;
    release(&sem_arr[id].lock);

    return 1;
}

uint64
sys_sem_up(void)
{
    int id;
    argint(0, &id);

    if (id < 0 || id >= MAXSEM) 
    {
        return 0;
    }

    acquire(&sem_arr[id].lock);

    if (sem_arr[id].in_use == 0)
    {
        release(&sem_arr[id].lock);
        return 0;
    }

    sem_arr[id].value++;
    if(sem_arr[id].value == 1){
        wakeup(&sem_arr[id]);
    }

    release(&sem_arr[id].lock);
    return 1;
}

uint64
sys_sem_down(void)
{
    int id;
    argint(0, &id);

    if (id < 0 || id > MAXSEM)
        return 0;

    acquire(&sem_arr[id].lock);

    if (sem_arr[id].in_use == 0)
    {
        release(&sem_arr[id].lock);
        return 0;
    }

    while (sem_arr[id].value == 0)
    {
        sleep(&sem_arr[id], &sem_arr[id].lock);
    }
    
    sem_arr[id].value--;
    release(&sem_arr[id].lock);
    return 1;
}

