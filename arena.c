#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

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
 * Allocates new aligned memory inside the Arena with the
 * specified size and align
 * 
 * Note: size == 0 returns a valid pointer only consuming padding
 */
void* arena_alloc (Arena *a, size_t size, size_t align){

    uintptr_t address = (uintptr_t)a->memory + a->offset;

    if ((align & (align - 1)) || align == 0 || address + align - 1 < address){
        return NULL;
    }

    uintptr_t aligned_address = address + align - 1;
    aligned_address = aligned_address & ~(align - 1);

    uintptr_t aligned_offset = aligned_address - (uintptr_t) a->memory;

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
