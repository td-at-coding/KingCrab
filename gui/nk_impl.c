// #define NK_INT8   signed char
// #define NK_UINT8  unsigned char
// #define NK_INT16  signed short
// #define NK_UINT16 unsigned short
// #define NK_INT32  signed int
// #define NK_UINT32 unsigned int
// #define NK_SIZE_TYPE unsigned long
// #define NK_POINTER_TYPE unsigned long

#include "../cpu/types.h"

void memory_copy(const void *source, const void *dest, int nbytes);
void memory_set(void * dest, u8 val, u32 len);

#define NK_ASSERT(expr)
#define NK_MEMCPY memory_copy
#define NK_MEMSET memory_set

__attribute__((used))
void *memcpy(void * restrict dest, const void * restrict src, unsigned int n);



#define NK_IMPLEMENTATION
#include "nuklear.h"

void *memcpy(void *restrict dest, const void *restrict src, unsigned int n)
{
    for (unsigned int i = 0; i < n; i++)
    {
        ((char*)dest)[i] = ((char*)src)[i];
    }
}
