#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "arena.h"

/*
 * Initializes an Arena struct with the specified capacity
 * capacity should be a power of 2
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
void* arena_alloc (Arena *a, size_t size, size_t align){
    // TODO maybe handle size == 0 somehow?

    if ((align & (align - 1)) || align == 0){
        return NULL;
    }

    size_t aligned_offset = (a->offset + align - 1) & ~(align - 1); 

    // TODO grow arena when full?
    if (aligned_offset > a->capacity || 
        size > a->capacity - aligned_offset){
        return NULL;
    }

    void *p = a->memory + aligned_offset;
    a->offset = aligned_offset + size;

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

/*
 * I dont know how this works, copied from internet
 */
int next_power_of_two(int n){
    if (n <= 1)
        return 0;

    n--;

    n |= (n >> 1);
    n |= (n >> 2);
    n |= (n >> 4);
    n |= (n >> 8);
    n |= (n >> 16);

    return n+1;
}
