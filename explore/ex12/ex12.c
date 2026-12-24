#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int tenant_a = 100;
  int tenant_b = 200;

  const int *reader = &tenant_a;
  int *writer = &tenant_a;

  printf("reader: %p val: %d | writer: %p val:%d \n", (void *)reader, *reader,
         (void *)writer, *writer);
  *writer = 500;
  printf("reader: %p val: %d | writer: %p val:%d \n", (void *)reader, *reader,
         (void *)writer, *writer);
  reader = &tenant_b;
  *writer = 900;
  printf("reader: %p val: %d | writer: %p val:%d \n", (void *)reader, *reader,
         (void *)writer, *writer);

         
  return EXIT_SUCCESS;
}