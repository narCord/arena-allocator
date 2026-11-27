#include <stdio.h>
#include <stdlib.h>

#include "arena.h"

/*
 * Initializes an Arena struct with the specified capacity
 */
Arena init_arena(int capacity){
    Arena a;
    
    a.memory = malloc(capacity);
    // Checks if malloc fails
    a.capacity = a.memory ? capacity : 0;
    a.offset = 0;

    return a;
}

/*
 * Allocates new memory inside the Arena with the
 * specified size
 */
void* arena_alloc (Arena *a, size_t size){
    if (size > a->capacity - a->offset)
        return NULL;

    void *p = a->memory + a->offset;
    a->offset += size;

    return p;
}

/*
 * Frees the memory from an Arena and resets 
 * every value to 0 / NULL
 */
void arena_destroy(Arena *a){
    free(a->memory);
    a->memory = NULL;
    a->capacity = 0;
    a->offset = 0;
}
