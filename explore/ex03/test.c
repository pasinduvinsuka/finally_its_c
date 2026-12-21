#include <stdio.h>

int main(void) {

    int a = 10;
    int b = 20;
    int c = 30;

    int *p = &a; // store the address of the a (integer pointer to a)
    int *q = &b; // store the address of the b (integer pointer to b)
    int *r = p; // copy the address stored in the pointer p into thhe pointer r (now p and r both points to a)

    *r = 50; // change the value of a into 50

    p = q; // copy the address stored in the int pointer q into the int pointer p. (now p and q both points to b)

    *p = 100; // store the value 100 in the address locaion where int pointer p points to (now b is equal to 100)

    q = &c; // store the address of the c (integer pointer to c)

    // dereferenced value of r is 50
    // so now store the value 50 + 10 which is 60 in the address location where q int pointer points to ( c = 60)
    *q = *r + 10;

    // dereferenced value of p is 100
    // dereferenced vale of q is 60
    // store the value 160 in the address location where r int pointer is currently points to (a = 160)
    *r = *p + *q;

    return 0;
}