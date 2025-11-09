#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
  int pid = getpid();
  printf(1, "Testing show_process_family for pid %d\n", pid);
  show_process_family(pid);
  exit();
}
