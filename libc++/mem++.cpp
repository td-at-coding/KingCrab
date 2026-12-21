#include "mem++.h"
#include "mem.h"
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
    kfree(ptr);
}