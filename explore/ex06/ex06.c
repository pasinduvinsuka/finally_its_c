#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  uint32_t value = 0x12345678;
  void *ptr = &value;

  uint32_t *p = (uint32_t *)ptr;
  unsigned char *q = (unsigned char *)ptr;

  printf("original hexadecimal value: %x\n", value);
  printf("original variable's address: %p\n", ptr);
  printf("address stored in pointer p: %p, address stored in pointer q: %p\n",
         (void *)p, (void *)q);
  printf("size of original variable: %zu\n", sizeof(value));
  printf("size of pointer p: %zu bytes , q: %zu bytes\n", sizeof(p), sizeof(q));

  printf("--- Individual bytes ---\n");
  for (size_t i = 0; i < sizeof(value); i++) {
    printf("Byte %zu | Address: %p | Value: %x \n", i, (void *)(q + i),
           *(q + i));
  }

  return EXIT_SUCCESS;
}