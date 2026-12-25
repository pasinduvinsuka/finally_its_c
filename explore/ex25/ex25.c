#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

jmp_buf checkpoint;

void risky_operation(void) {
  printf("Entered risky operation.\n");

  printf("Something went wrong.\n");
  longjmp(checkpoint, 7);
  printf("Leaving risky operation.\n");
}

int main(void) {
  printf("Program started.\n");
  if (setjmp(checkpoint) == 0) {
    printf("Normal execution\n");
    risky_operation();
    printf("Risky operation completed.\n");
  } else {
    printf("Recovery execution\n");
  }
  printf("Program finished.\n");
  return EXIT_SUCCESS;
}