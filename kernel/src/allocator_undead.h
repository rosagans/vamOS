#ifndef ALLOCATOR_UNDEAD_H
#define ALLOCATOR_UNDEAD_H

#include <stddef.h>

void* malloc_undead(size_t size, size_t alignment);
void* calloc_undead(size_t size, size_t alignment);

#endif