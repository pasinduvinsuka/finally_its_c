#include <stdio.h>
#include <stdlib.h>


void array_behaviour(){
	int *int_array = malloc(sizeof(int) * 3);
	int_array[0] = 1;
	int_array[1] = 2;
	int_array[2] = 3;
	*(int_array+ 3) = 4;

	printf("size of int_array integer pointer is:%zu\n", sizeof(int_array));
    printf("address of the first byte allocated in the heap related to the int_array:%p\n",int_array);
	printf("1 st element in the int_array is:%d\n",*int_array);
	printf("2 nd element in the int_array is:%d\n",*(int_array+1));
}

    void array_of_pointers(){
        /*this will allocate 24 bytes in the heap (64-bit pc) and then return the address of the 0th byte in 
        that allocated memory block.
        */
        char **string_array = malloc(sizeof(char *) * 3);
        printf("addreess from the malloc: %p\n",*string_array);

        string_array[0] = "foo";
        printf("address of the string_array (stack): %p\n",&string_array);
        printf("address stored in string_array(heap 0th byte address): %p\n",string_array);
        printf("address where f site in .rodate: :%p\n",*string_array);
        printf("value of the address related to the .rodata: %c\n",**string_array);
        printf("value stored in the string_array:%s\n",*string_array);
    }

    int main(){
        //array_behaviour();
        array_of_pointers();
        return 0;
    }


