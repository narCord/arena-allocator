#ifndef _ALIB_
#define _ALIB_

/*
 * Arena implementation in C
 */

#include <stdio.h>
#include <stdint.h>

typedef struct Arena Arena;

struct Arena{
    uint8_t *memory;
    size_t capacity;
    size_t offset;
};

Arena   init_arena(size_t capacity);
void*   arena_alloc(Arena *a, size_t size, size_t align);
void    arena_reset(Arena *a);
size_t  arena_mark(Arena *a);
void    arena_restore(Arena *a, size_t mark);
void    arena_destroy(Arena *a);

#endif
