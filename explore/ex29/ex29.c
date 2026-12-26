#define _GNU_SOURCE

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

sigjmp_buf checkpoint;
int global_value = 10;

int main(void) {
  int ordinary = 10;
  volatile int preserved = 10;
  static int persistent = 10;
  int unchanged = 10;

  if (sigsetjmp(checkpoint, 1) == 0) {
    // normal execution
    ordinary = 100;
    preserved = 200;
    persistent = 300;
    global_value = 400;

    siglongjmp(checkpoint, 5);
  } else {
    // recovery execution
    printf("--- Recovery information ---\n"
           "Preserved variable : %d\n"
           "Static variable    : %d\n"
           "Global variable    : %d\n"
           "Unchanged variable : %d\n",
           preserved, persistent, global_value, unchanged);
  }

  return EXIT_SUCCESS;
}