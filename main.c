#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

#define HEAP_SIZE 1024  // 1KB of memory for our "heap"

static uint8_t heap[HEAP_SIZE];
static size_t next_index = 0;

// Custom malloc: Hands out memory from our pool
void* my_malloc(size_t size) {
    if (next_index + size > HEAP_SIZE) {
        printf("Error: Out of Memory\n");
        return NULL;
    }
    
    void* ptr = &heap[next_index];
    next_index += size;
    return ptr;
}

// Resets the memory pool
void my_free_all() {
    next_index = 0;
    printf("Memory pool cleared.\n");
}

int main() {
    printf("--- Memory Allocator Project ---\n");

    // Allocate an integer
    int* val = (int*)my_malloc(sizeof(int));
    if (val) {
        *val = 42;
        printf("Allocated integer at address: %p with value: %d\n", (void*)val, *val);
    }

    // Allocate a small array
    char* str = (char*)my_malloc(10 * sizeof(char));
    printf("Allocated 10 bytes for a string. Used memory: %zu bytes\n", next_index);

    my_free_all();
    return 0;
}