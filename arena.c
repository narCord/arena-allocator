#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
 * Resets the arena offset to the start and sets
 * all memory to a pattern if flag is set
 */
void arena_reset(Arena *a){
    #ifdef ARENA_RESET_WITH_PATTERN
        memset(a->memory, 0xDEDE0, a->offset);
    #endif
    a->offset = 0;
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
