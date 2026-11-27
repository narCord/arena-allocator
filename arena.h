#include <stdio.h>
#include <stdint.h>

typedef struct Arena Arena;

struct Arena{
    uint8_t *memory;
    size_t capacity;
    size_t offset;
};

Arena init_arena(int capacity);
void* arena_alloc(Arena *a, size_t size);
void  arena_destroy(Arena *a);
