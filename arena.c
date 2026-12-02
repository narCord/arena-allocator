#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#include "arena.h"

#define ARENA_PATTERN_FOR_RESET 0xDE

/*
 * Initializes an Arena struct with the specified capacity
 * capacity should be a power of 2
 */
Arena init_arena(size_t capacity){
    Arena a;

    a.memory = mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    // Checks if mmap fails
    if (a.memory != MAP_FAILED){
        a.capacity = capacity;
    } else{
        a.memory = NULL;
        a.capacity = 0;
    }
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
 * Returns the current the current arena offset
 * for use in arena_restore
 */
size_t arena_mark(Arena *a){
    return a->offset;
}

/*
 * Restores the memory pointer back to the mark
 * If the ARENA_RESET_WITH_PATTERN flag is set
 * it will replace all memory bytes with ARENA_PATTERN_FOR_RESET
 */
void arena_restore(Arena *a, size_t mark){
    assert(mark <= a->offset);
    #ifdef ARENA_RESET_WITH_PATTERN
        memset(a->memory + mark, ARENA_PATTERN_FOR_RESET, a->offset - mark);
    #endif
    a->offset = mark;
}

/*
 * Resets the arena offset to the start and sets
 * all memory to a pattern if flag is set
 */
void arena_reset(Arena *a){
    arena_restore(a, 0);
}

/*
 * Frees the memory from an Arena and resets 
 * every value to 0 / NULL
 */
void arena_destroy(Arena *a){
    if (a->memory != NULL) munmap(a->memory, a->capacity);
    a->memory = NULL;
    a->capacity = 0;
    a->offset = 0;
}
