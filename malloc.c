#include <stdio.h>
#include <unistd.h>

// block linked list structure
typedef struct block {
    size_t size;
    int free;
    struct block* next;
} block_t;

// head of free list
block_t* free_list = NULL;

// helper to request memory
block_t* request_space(size_t size) {
    block_t* block = sbrk(0); // get current program break
    void* request = sbrk(size + sizeof(block_t)); // request space for header + data

    if (request == (void*) -1) {
        return NULL; // sbrk failed
    }

    block->size = size;
    block->free = 0;
    block->next = NULL;
    return block;
}

// helper to show entire free list info
void print_memory_map() {
    printf("\n=== MEMORY MAP ===\n");
    block_t* current = free_list;
    int block_num = 0;
    
    while (current) {
        printf("Block %d: ", block_num);
        printf("addr=%p, ", (void*)current);
        printf("size=%zu, ", current->size);
        printf("free=%s, ", current->free ? "YES" : "NO");
        printf("next=%p\n", (void*)current->next);
        
        current = current->next;
        block_num++;
    }
    printf("==================\n\n");
}

// get what's actually needed
void split_block(block_t* block, size_t size) {
    // only split if there's enough space left for another block
    // need space for: new block's data + header
    if (block->size >= size+sizeof(block_t)+1) {
        // create new block in the remaining space
        block_t* new_block = (block_t*)((char*)block + sizeof(block_t) + size);
        new_block->size = block->size - size - sizeof(block_t);
        new_block->free = 1;
        new_block->next = block->next;
        
        // update current block
        block->size = size;
        block->next = new_block;
    }
}

// merge free adjacent blocks
void coalesce_free_blocks() {
    block_t* current = free_list;

    while (current && current->next) {
        if (current->free && current->next->free) {
            // merge and adjust next.next
            current->size += sizeof(block_t) + current->next->size;
            current->next = current->next->next;
            
            // keep trying for more
            continue;
        }
        current = current->next;
    }
}

void free(void* ptr) {
    if (!ptr) {
        return;
    }

    // get header: user pointer - 1 block_t
    block_t* block = (block_t*)ptr-1;
    block->free =1; // mark as free

    coalesce_free_blocks(); // try merges
}

void* malloc(size_t size) {
    if (size ==0) {
        return NULL;
    }

    // align size to 8 bytes (mutiples of 8) for performance
    size = (size + 7) & ~7;

    block_t* block;

    // first call: free_list is NULL
    if (!free_list) {
        block = request_space(size);
        if (!block) {
            return NULL; // out of memory
        }
        free_list = block;
        return (void*)(block+1); // return pointer to user data
    }

    // search for free block big enough
    block = free_list;
    while (block) {
        if (block->free && block->size >= size) {
            split_block(block, size); // split before
            // found and mark as used
            block->free =0;
            return (void*)(block+1);
        }
        // check if it's last block
        if (!block->next) {
            // no more, request more memory
            block_t* new_block = request_space(size);
            if (!new_block) {
                return NULL;
            }
            block->next = new_block; // add link
            return (void*)(new_block+1);
        }
        block = block->next;
    }

    return NULL;
}

int main() {
        printf("=== Full Test of Implementation ===\n");
    
    int* a = malloc(100);
    int* b = malloc(100);
    int* c = malloc(100);
    
    printf("Allocated three 100-byte blocks\n");
    print_memory_map();
    
    free(b);
    printf("Freed middle block\n");
    print_memory_map();
    
    int* d = malloc(20);
    printf("Allocated 20 bytes (should split freed block)\n");
    print_memory_map();
    
    free(a);
    free(c);
    free(d);
    printf("Freed everything (should coalesce)\n");
    print_memory_map();



    // printf("Testing coalescing\n\n");
    
    // int* a = malloc(100);
    // int* b = malloc(100);
    // int* c = malloc(100);
    
    // print_memory_map();
    
    // free(a);
    // printf("\nFreed 'a'\n");
    // print_memory_map();
    
    // free(c);
    // printf("Freed 'c'\n");
    // print_memory_map();
    
    // free(b);
    // printf("Freed 'b' - should coalesce all three!\n");
    // print_memory_map();



    // printf("Testing malloc\n\n");

    // int* a = malloc(100);
    // printf("Allocated 100 bytes\n");
    // print_memory_map();
    
    // int* b = malloc(50);
    // printf("Allocated 50 bytes\n");
    // print_memory_map();
    
    // free(a);
    // printf("Freed 100-byte block\n");
    // print_memory_map();
    
    // int* c = malloc(20);
    // printf("Allocated 20 bytes, should split the 100-byte block\n");
    // print_memory_map();



    // print_memory_map(); // empty at start, called after memory management states
    
    // int* a = malloc(10);
    // printf("Allocated 'a' (10 bytes)\n");
    // print_memory_map();
    
    // int* b = malloc(20);
    // printf("Allocated 'b' (20 bytes)\n");
    // print_memory_map();
    
    // free(a);
    // printf("Freed 'a'\n");
    // print_memory_map();
    
    // int* c = malloc(5);
    // printf("Allocated 'c' (5 bytes) - should reuse 'a'\n");
    // print_memory_map();



    // // allocate memory
    // int* nums = malloc(5 * sizeof(int));
    // printf("Allocated array at: %p\n", (void*)nums);
    
    // // use it
    // for (int i = 0; i < 5; i++) {
    //     nums[i] = i * 10;
    // }
    
    // // print values
    // printf("Values: ");
    // for (int i = 0; i < 5; i++) {
    //     printf("%d ", nums[i]);
    // }
    // printf("\n");
    
    // // allocate more
    // char* str = malloc(20);
    // printf("Allocated string at: %p\n", (void*)str);
    
    // // free 1st allocation
    // free(nums);
    // printf("Freed nums\n");
    
    // // allocate again, should reuse freed block
    // int* reused = malloc(3 * sizeof(int));
    // printf("Reused block at: %p\n", (void*)reused);
    
    // if (reused == nums) {
    //     printf("SUCCESS: Reused the freed block!\n");
    // }
    
    return 0;
}