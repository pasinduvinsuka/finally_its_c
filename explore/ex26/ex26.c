#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

jmp_buf checkpoint;

void read_memory(void) {
  printf("Reading memory.\n");
  longjmp(checkpoint, 5);
}

void process_row(void) {
  printf("Processing row.\n");
  read_memory();
  printf("Row completed.\n");
}

void execute_kernel(void) {
  printf("Executing kernel.\n");
  process_row();
  printf("Kernel completed.\n");
}

int main(void) {
  printf("Program started.\n");

  if (setjmp(checkpoint) == 0) {
    execute_kernel();
  } else {
    printf("Recovered from memory fault.\n");
  }
  printf("Program finished. \n");
  return EXIT_SUCCESS;
}