#include <stdio.h>

int main() {
    int numbers[5] = {10, 20, 30, 40, 50};
    int* p = numbers;  // Point to first element
    
    printf("p points to: %p, value: %d\n", (void*)p, *p);
    printf("p+1 points to: %p, value: %d\n", (void*)(p+1), *(p+1));
    printf("p+2 points to: %p, value: %d\n", (void*)(p+2), *(p+2));
    
    printf("\nAddress differences:\n");
    printf("p+1 - p = %ld bytes\n", (long)((char*)(p+1) - (char*)p));
    
    return 0;
}