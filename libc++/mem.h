#ifndef MEM_H
#define MEM_H

#include "../cpu/types.h"



extern "C" void memory_copy(const void *source, const void *dest, int nbytes);
extern "C" void memory_set(void * dest, u8 val, u32 len);
void* kmalloc(u32 size);
void kfree(void* ptr);

#endif