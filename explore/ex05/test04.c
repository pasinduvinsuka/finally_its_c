#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  int arr[] = {10, 20, 30, 40, 50};

  int *p = arr + 1; // intially p points to the second element which is 20
  int *q = arr + 4; // intially q points to the last element which is 50

  //----Q1 — Pointer subtraction
  // q - p = 4 - 1 =3

  // p - q = 1 - 4 = -3

  //*p = 20

  //*q = 50

  //*(q - 2) = 30

  //----Q2 — One-past-the-end

  int arr2[] = {10, 20, 30, 40, 50};

  // C explicitly allows to construct a pointer one past the end element
  // so this is valid
  // {10, 20, 30, 40, 50,_ }
  int *end = arr2 + 5;

  // end = end- 1
  // now the int pointer *end is pointing to the last element of the arr
  end--;
  printf("%d\n", *end);

  //-----Q3 — Independent memory regions
  int a[5]; // an array called a with 5 contiguous memeory blocks
  int b[5]; // an array called b with 5 contiguous memroy blocks

  // this is an undefined behaviour under the C standards
  // in C, in order to perform the pointer substraction, the both pointers
  // should belong to the same array object; including it's one past the end
  // position

  //let's say that the compiler has placed the memroy related to the a and b
  // next to each other. but still it's invalid and gives us an undefined 
  // behaviour becaause stil a and b is not related to the same array object
  ptrdiff_t distance = b - a;

  return EXIT_SUCCESS;
}