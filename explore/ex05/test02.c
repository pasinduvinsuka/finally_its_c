#include <stdlib.h>
int main(void) {

  // test 02:

  int arr[] = {10, 20, 30, 40, 50};
  int *p = arr;

  // read the value from the next location and increment it by one
  // this won't modify the value stored in the original location
  // this won't move the pointer p to the next location
  // just a temporary read from the value stored in the next location
  // p is still pointing to the 1 st elenment which is 10
  // a = 20
  int a = *(p + 1);

  // moves the pointer to the next location permenantly.
  // then dereference and read the value from it
  // p is now pointing to the 2nd elemebt which is 20
  // b = 20
  int b = *(++p);

  // prefix increment
  // *p = *p + 1
  // c = *p
  // so now the value which was stored in the 2nd element got incremented by 1
  // c is still pointing to the second element
  // c = 21
  int c = ++(*p);

  // postfix increment
  // d = *p  =21
  // *p = *p + 1
  // this will increment the values stored in the 2 nd element by 1
  // so now the value stored in the 2nd element will become 22
  // d = 21
  // but the pointer is still pointing to the second element
  int d = (*p)++;

  // postfix increment
  // *(p++)
  // e = *p
  // this will moves the pointer to the next location which is 3rd element
  // e =22
  int e = *p++;

  // get the value stored from the location where currently p is pointing to
  // p = 35
  int f = *p + 5;
  return EXIT_SUCCESS;
}