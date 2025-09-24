#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void main(){
  printf("Running for %d ticks\n", uptime());
  exit(0);
}