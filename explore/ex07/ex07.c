#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {

  uint32_t value = 0x12345678;
  void *ptr = &value;

  uint32_t *p = (uint32_t *)ptr;
  unsigned char *q = (unsigned char *)ptr;

  *(q + 0) = 0xFF;
  *(q + 2) = 0xAA;
  *(q + 3) = 0x00;
  *(q + 1) = 0xBB;

  printf("entier integer in hexadecimal:%x\n", *p);
  for (size_t i = 0; i < sizeof(value); i++) {
    printf("byte index:%zu stored value:%x \n", i, *(q + i));
  }
  printf("original variable address: %p\n", ptr);

  return EXIT_SUCCESS;
}