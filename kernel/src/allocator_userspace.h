#ifndef ALLOCATOR_USERSPACE_H
#define ALLOCATOR_USERSPACE_H

typedef struct Node {
    void* addr;
    struct Node* next;
} Node;


#endif