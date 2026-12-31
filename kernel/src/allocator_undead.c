#include "allocator_undead.h"
#include "memory.h"
#include <stdint.h>
#include "panic.h"
#include "assert.h"



#define ARENA_START 0x00100000
#define ARENA_MAX   0x00400000


static uintptr_t current_heap = ARENA_START;


void* malloc_undead(size_t size, size_t alignment) {

    uintptr_t aligned_addr = (current_heap - 1) + alignment - ((current_heap - 1) % alignment);

    if (aligned_addr + size >= ARENA_MAX) {
        kernel_panic("Undead allocator is out of memory: attempted to allocate %d bytes, exceed 0x80000 limit", size);
    }
    assert(aligned_addr % alignment == 0)

    current_heap = aligned_addr + size;
    return (void*) aligned_addr;
}

void* calloc_undead(size_t size, size_t alignment) {
    void* ptr = malloc_undead(size, alignment);
    memzero(ptr, size);
    return ptr;
}