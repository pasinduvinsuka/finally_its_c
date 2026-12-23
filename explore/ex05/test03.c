#include <stdlib.h>
int main(void) {
  int arr[] = {5, 15, 25, 35, 45};

  // initially points to the first element of the arr
  int *p = arr;

  // dereference the pointer p
  // a = *p = 5
  // do a postfix increment
  // *p = *p + 1 = 6
  // current pointer index = 0
  // {6, 15, 25, 35, 45}
  int a = (*p)++;

  // do a prefix increment
  // *p = *p +1 = 7;
  // b = *p = 7
  // dereference the pointer p and get the value stored which is 15
  // current pointer index = 0
  // {7, 15, 25, 35, 45}
  int b = ++(*p);

  // dereference the pointer p
  // c = *p = 7
  // do a postfix increment
  // pointer will move to the next element
  // current pointer index = 1
  // {7, 15, 25, 35, 45}
  int c = *(p++);

  // prefix increment
  // p = p + 1 moves the pointer to the next element
  // current pointer index = 2
  // dereference and read the value
  // d = * p = 25
  // {7, 15, 25, 35, 45}
  int d = *(++p);

  // dereference the pointer p
  // e = *p = 25
  // do a postfix increament
  // *p = *p + 1 = 26
  // current pointer index = 2
  // {7, 15, 26, 35, 45}
  int e = (*p)++;

  // prefix increment
  // *p = *p + 1 = 27
  // f = *p = 27
  // current pointer index = 2
  // {7, 15, 27, 35, 45}
  int f = ++(*p);

  return EXIT_SUCCESS;
}