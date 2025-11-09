#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
  printf(1, "Testing make_duplicate syscall...\n");

  int res = make_duplicate("README");
  if(res == 0) {
    printf(1, "Duplicate completed successfully.\n");
  } else if(res == -1) {
    printf(1, "Source file does not exist!\n");
  } else {
    printf(1, "Error occurred during duplication.\n");
  }

  exit();
}
