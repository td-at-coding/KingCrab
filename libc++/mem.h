#ifndef MEM_H
#define MEM_H

#include "../cpu/types.h"
#include <stddef.h>

struct BlockHeader {
    u32 size;
    bool free;
    BlockHeader* next;
};


void memory_copy(const u8 *source, u8 *dest, int nbytes);
void memory_set(u8 *dest, u8 val, u32 len);
/* At this stage there is no 'free' implemented. */
void* kmalloc(u32 size);
void kfree(void* ptr);
void* operator new(size_t size);
void* operator new[](size_t size);
void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;

#endif