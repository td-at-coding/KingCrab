#include "mem.h"

static BlockHeader* heapStart = nullptr;

void memory_copy(const u8 *source, u8 *dest, int nbytes) {
    int i;
    for (i = 0; i < nbytes; i++) {
        *(dest + i) = *(source + i);
    }
}

void memory_set(u8 *dest, u8 val, u32 len) {
    u8 *temp = (u8 *)dest;
    for ( ; len != 0; len--) *temp++ = val;
}

/* This should be computed at link time, but a hardcoded
 * value is fine for now. Remember that our kernel starts
 * at 0x1000 as defined on the Makefile */
#define HEAP_START 0x100000
#define HEAP_SIZE  0x100000

static u32 heap_current = HEAP_START;
static u32 heap_end = HEAP_START + HEAP_SIZE;

void* heap_alloc(u32 size)
{
    if (size == 0)
        return nullptr;

    // Align to 8 bytes
    size = (size + 7) & ~7;

    if (heap_current + size > heap_end)
        return nullptr;

    u32 address = heap_current;

    heap_current += size;

    return (void*)address;
}

void* kmalloc(u32 size)
{
    BlockHeader* current = heapStart;

    // Find a free block large enough
    while (current)
    {
        if (current->free && current->size >= size)
        {
            current->free = false;
            return (void*)(current + 1);
        }

        current = current->next;
    }

    // No available block: allocate from heap
    BlockHeader* block = (BlockHeader*)heap_alloc(
        sizeof(BlockHeader) + size
    );

    if (!block)
        return nullptr;

    block->size = size;
    block->free = false;
    block->next = heapStart;

    heapStart = block;

    return (void*)(block + 1);
}

void kfree(void* ptr)
{
    if (!ptr)
        return;

    BlockHeader* block =
        ((BlockHeader*)ptr) - 1;

    block->free = true;
}

void* operator new(size_t size) {
    return kmalloc(size);
}
void* operator new[](size_t size)
{
    return kmalloc(size);
}


void operator delete(void* ptr) noexcept {
    kfree(ptr);
}

void operator delete[](void *ptr) noexcept
{
    delete ptr;
}
