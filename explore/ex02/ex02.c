#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int tenant_a = 10;
  int tenant_b = 20;

  int *p = &tenant_a;
  int *q = p;
  *q = 100;
  printf("tenant_a val: %d, tenant_b val: %d\n", tenant_a, tenant_b);
  printf("dereferenced pointer p: %d, q: %d\n", *p, *q);
  printf("address stored in p: %p, q: %p\n", (void *)p, (void *)q);

  p = &tenant_b;
  *p = 200;
  printf("tenant_a val: %d, tenant_b val: %d\n", tenant_a, tenant_b);
  printf("dereferenced pointer p: %d, q: %d\n", *p, *q);
  printf("address stored in p: %p, q: %p\n", (void *)p, (void *)q);

  return EXIT_SUCCESS;
}