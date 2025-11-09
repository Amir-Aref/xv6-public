#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"      
#include "file.h"



int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
extern struct {
  struct spinlock lock;
  struct proc proc[NPROC];
} ptable;


int sys_show_process_family(void)
{
  int pid;
  if (argint(0, &pid) < 0)
    return -1;

  struct proc *p;
  struct proc *parent = 0;

  for(p = ptable.proc; p < &ptable.proc[NPROC]; p++){
    if(p->pid == pid && p->state != UNUSED){
      break;
    }
  }
  if(p == &ptable.proc[NPROC]){
    cprintf("Process with pid %d not found.\n", pid);
    return -1;
  }

  cprintf("My id: %d, My parent id: %d\n", p->pid, p->parent ? p->parent->pid : -1);

  int childCount = 0;
  for(struct proc *q = ptable.proc; q < &ptable.proc[NPROC]; q++){
    if(q->parent == p && q->state != UNUSED){
      cprintf("Child pid: %d\n", q->pid);
      childCount++;
    }
  }
  if(childCount == 0)
    cprintf("No children.\n");

  int siblingCount = 0;
  for(struct proc *q = ptable.proc; q < &ptable.proc[NPROC]; q++){
    if(q->parent == p->parent && q != p && q->state != UNUSED){
      cprintf("Sibling pid: %d\n", q->pid);
      siblingCount++;
    }
  }
  if(siblingCount == 0)
    cprintf("No siblings.\n");

  return 0;
}

static int
cheking_line(const char *line, int len, const char *kw)
{
  int klen = 0;
  while(kw[klen] && klen < 128) klen++;
  if(klen == 0) return 1;
  if(len < klen) return 0;

  for(int i = 0; i + klen <= len; i++){
    int j = 0;
    while(j < klen && line[i + j] == kw[j])
      j++;
    if(j == klen)
      return 1;
  }
  return 0;
}


int
set_priority_syscall(int pid, int new_priority)
{
  struct proc *p;

  if(new_priority < 0 || new_priority > 2)
    return -1;

  for(p = ptable.proc; p < &ptable.proc[NPROC]; p++) {
    if(p->pid == pid) {
      p->priority = new_priority;
      return 0;
    }
  }

  return -1; 
}

int
sys_set_priority_syscall(void)
{
  int pid, priority;

  if(argint(0, &pid) < 0 || argint(1, &priority) < 0)
    return -1;

  return set_priority_syscall(pid, priority);
}
