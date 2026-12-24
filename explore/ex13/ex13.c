#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int tenant_a = 100;
  int tenant_b = 200;

  int *normal = &tenant_a;

  // integer pointer to a constant
  // can change address where the pointer is pointing
  // but cannot change the value it is pointing to through the pointer
  const int *reader = &tenant_a;

  // constant pointer to an integer
  // cannot change the address where the pointing is pointing to
  // but can change the value it is pointing to through the pointer
  int *const fixed_writer = &tenant_a;

  // constnat pointer to a constant integer
  // cannot change both the pointer and the value it is pointing to
  const int *const fixed_reader = &tenant_a;

  *normal = 500;
  normal = &tenant_b;
  reader = &tenant_b;
  *fixed_writer = 900;
  *normal = 700;

  printf("normal       : %d\n"
         "reader       : %d\n"
         "fixed_writer : %d\n"
         "fixed_reader : %d\n"

         "tenant_a     : %d\n"
         "tenant_b     : %d\n",
         *normal, *reader, *fixed_writer, *fixed_reader, tenant_a, tenant_b);
  return EXIT_SUCCESS;
}