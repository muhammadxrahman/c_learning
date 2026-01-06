#include <stdio.h>
#include <unistd.h>

int main() {
    // curr heap boundary
    void* current_brk = sbrk(0);
    printf("Initial heap break: %p\n", current_brk);

    // request 1024 bytes from os
    void* new_memory = sbrk(1024);
    printf("Allocated 1024 bytes at: %p\n", new_memory);

    // check new heap boundary
    current_brk = sbrk(0);
    printf("New heap break: %p\n", current_brk);

    return 0;
}