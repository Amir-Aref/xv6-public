#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int pid1 = fork();
  if(pid1 == 0){
    for(int i = 0; i < 500000000; i++);
    printf(1, "Child 1 (High priority) finished\n");
    exit();
  }

  int pid2 = fork();
  if(pid2 == 0){
    for(int i = 0; i < 500000000; i++);
    printf(1, "Child 2 (Low priority) finished\n");
    exit();
  }

  sleep(10);
  set_priority_syscall(pid1, 0);
  set_priority_syscall(pid2, 2);

  printf(1, "Parent changed priorities (pid1=%d high, pid2=%d low)\n", pid1, pid2);

  wait();
  wait();

  printf(1, "Parent done.\n");
  exit();
}
