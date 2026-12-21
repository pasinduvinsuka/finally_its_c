#include <stdio.h>

int main(void) {
  int tenant_id = 10;
  int *ptr = &tenant_id;

  printf("value of tenant: %d\n", tenant_id);
  printf("address of tenant: %p\n", (void*)&tenant_id);
  printf("value stored inside ptr: %p\n", (void*)ptr);
  printf("address of ptr iteself: %p\n", (void*)&ptr);
  printf("dereferenced value of ptr %d\n", *ptr);

  *ptr = 99;
  printf("updated value of the tenant: %d\n", tenant_id);
  printf("size of tenant: %zu, size of ptr: %zu\n", sizeof(tenant_id), sizeof(ptr));
  
}